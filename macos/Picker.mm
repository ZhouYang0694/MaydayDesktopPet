#import "Controls.hpp"
#include "../core/Search.hpp"
using namespace controls;

// A translucent selection directly behind the text keeps the label readable
// in light, dark, inactive and reduced-transparency appearances.
@interface MDChoiceRow : NSTableRowView
@end
@implementation MDChoiceRow
- (NSBackgroundStyle)interiorBackgroundStyle {
    return NSBackgroundStyleNormal;
}
- (void)drawSelectionInRect:(NSRect)dirty {
    if (self.selectionHighlightStyle == NSTableViewSelectionHighlightStyleNone) return;
    CGFloat alpha = NSWorkspace.sharedWorkspace.accessibilityDisplayShouldIncreaseContrast ? .28 : .16;
    [[NSColor.controlAccentColor colorWithAlphaComponent:alpha] setFill];
    auto box = NSInsetRect(self.bounds, 7., 1.);
    [[NSBezierPath bezierPathWithRoundedRect:box xRadius:8. yRadius:8.] fill];
}
@end

@implementation MDLibrary {
    NSTableView *_list;
    NSSearchField *_search;
    NSTextField *_heading, *_hint;
    NSSegmentedControl *_variant, *_members;
    NSButton *_confirm, *_details;
    struct Row {
        const show::Style *item;
        std::string heading;
        int variant = -1;
    };
    std::vector<Row> _rows;
    BOOL _sync;
}
- (instancetype)initWithShelf:(MDShelf *)owner {
    if (!(self = [super initWithWindow:window(@"更换桌宠", 774, 512)])) return nil;
    self.shelf = owner;
    self.window.delegate = self;
    auto v = self.window.contentView;
    auto side = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 227, 512)];
    [v addSubview:side];
    line(v, NSMakeRect(226, 0, 1, 512));
    _search = [[NSSearchField alloc] initWithFrame:NSMakeRect(13, 472, 200, 26)];
    _search.placeholderString = @"搜索场景、歌曲";
    _search.accessibilityLabel = @"搜索桌宠";
    _search.delegate = self;
    _search.sendsSearchStringImmediately = YES;
    [side addSubview:_search];
    auto scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(0, 0, 226, 464)];
    scroll.drawsBackground = NO;
    scroll.hasVerticalScroller = YES;
    scroll.autohidesScrollers = YES;
    scroll.automaticallyAdjustsContentInsets = NO;
    scroll.contentInsets = NSEdgeInsetsMake(4, 0, 8, 0);
    _list = [[NSTableView alloc] initWithFrame:scroll.bounds];
    auto col = [[NSTableColumn alloc] initWithIdentifier:@"collection"];
    col.width = 201;
    [_list addTableColumn:col];
    _list.headerView = nil;
    _list.style = NSTableViewStyleInset;
    _list.allowsMultipleSelection = NO;
    _list.backgroundColor = NSColor.clearColor;
    _list.intercellSpacing = NSMakeSize(0, 2);
    _list.columnAutoresizingStyle = NSTableViewUniformColumnAutoresizingStyle;
    _list.floatsGroupRows = NO;
    _list.delegate = self;
    _list.dataSource = self;
    _list.accessibilityLabel = @"桌宠款式";
    _list.target = self;
    _list.doubleAction = @selector(confirm:);
    scroll.documentView = _list;
    [side addSubview:scroll];
    _heading = label(v, @"", NSMakeRect(245, 448, 510, 37), 23., NSFontWeightSemibold);
    _heading.alignment = NSTextAlignmentCenter;
    _hint = label(v, @"", NSMakeRect(248, 165, 504, 25), 13., NSFontWeightRegular, YES);
    _hint.alignment = NSTextAlignmentCenter;
    auto items = [NSMutableArray arrayWithObject:@"全员"];
    for (auto name : show::names)
        [items addObject:@(name)];
    _members = segments(v, items, NSMakeRect(294, 78, 412, 29), YES, self, @selector(memberChanged:));
    _members.accessibilityLabel = @"出场成员，可多选";
    line(v, NSMakeRect(227, 61, 547, 1));
    _details = button(v, @"看名片", NSMakeRect(242, 14, 96, 33), self, @selector(openCard:));
    NSButton *cancel = button(v, @"取消", NSMakeRect(571, 14, 86, 33), self, @selector(cancel:));
    cancel.keyEquivalent = @"\e";
    _confirm = button(v, @"更换", NSMakeRect(661, 14, 97, 33), self, @selector(confirm:));
    _confirm.keyEquivalent = @"\r";
    return self;
}
- (NSInteger)numberOfRowsInTableView:(NSTableView *)table {
    return _rows.size();
}
- (NSTableRowView *)tableView:(NSTableView *)table rowViewForRow:(NSInteger)row {
    return [MDChoiceRow new];
}
- (BOOL)tableView:(NSTableView *)table isGroupRow:(NSInteger)row {
    return !_rows.at(row).item;
}
- (CGFloat)tableView:(NSTableView *)table heightOfRow:(NSInteger)row {
    return _rows.at(row).item ? 43 : 29;
}
- (BOOL)tableView:(NSTableView *)table shouldSelectRow:(NSInteger)row {
    return _rows.at(row).item != nullptr;
}
- (NSView *)tableView:(NSTableView *)table viewForTableColumn:(NSTableColumn *)col row:(NSInteger)row {
    const auto &r = _rows.at(row);
    auto cell = [[NSTableCellView alloc] initWithFrame:NSMakeRect(0, 0, 202, r.item ? 43 : 29)];
    if (!r.item) {
        cell.textField =
            label(cell, cocoa::text(r.heading), NSMakeRect(5, 2, 183, 19), 11.5, NSFontWeightSemibold, YES);
        return cell;
    }
    auto thumb = [[NSImageView alloc] initWithFrame:NSMakeRect(3, 3, 49, 37)];
    thumb.imageScaling = NSImageScaleProportionallyUpOrDown;
    thumb.image = image(self.shelf, "thumbs", r.item->id + ".png");
    cell.imageView = thumb;
    [cell addSubview:thumb];
    bool found = r.variant >= 0 && r.item->cards.size() > 1;
    cell.textField = label(cell, cocoa::text(r.item->name), NSMakeRect(60, found ? 19 : 11, 139, 22), 13.);
    if (found)
        label(cell, cocoa::text(r.item->cards[r.variant].variant), NSMakeRect(60, 2, 139, 18), 11.5,
              NSFontWeightRegular, YES);
    return cell;
}
- (void)tableViewSelectionDidChange:(NSNotification *)change {
    auto row = _list.selectedRow;
    if (_sync || row < 0 || row >= NSInteger(_rows.size()) || !_rows[row].item) return;
    _choice = self.shelf->_desk.memory(_rows[row].item->id);
    if (_rows[row].variant >= 0) _choice.variant = _rows[row].variant;
    [self redraw];
}
- (void)controlTextDidChange:(NSNotification *)note {
    if (note.object == _search) [self filter:YES];
}
- (void)filter:(BOOL)typing {
    auto query = show::foldText(_search.stringValue.UTF8String ?: "");
    auto hits = show::search(query);
    _sync = YES;
    [_list deselectAll:nil];
    _rows.clear();
    std::string last;
    NSInteger selected = -1;
    if (!query.empty()) _rows.push_back({nullptr, hits.empty() ? "没找到，换个词试试" : "搜索结果"});
    for (auto &hit : hits) {
        auto &style = hit.style();
        if (query.empty() && style.section != last) {
            _rows.push_back({nullptr, style.section});
            last = style.section;
        }
        if (selected < 0 && (query.empty() ? style.id == _choice.id : true))
            selected = NSInteger(_rows.size());
        _rows.push_back({&style, {}, hit.variant});
    }
    [_list reloadData];
    _details.enabled = _confirm.enabled = !hits.empty();
    self.sample.hidden = hits.empty();
    if (hits.empty()) {
        _heading.stringValue = @"没有匹配的场景";
        _hint.stringValue = @"试试「校服」「LOVE」或「三好」";
        [_hint setFrameOrigin:NSMakePoint(248, 248)];
        _variant.hidden = _members.hidden = YES;
    }
    if (selected >= 0) {
        if (!query.empty()) _choice = hits.front().pick(self.shelf->_desk);
        [_list selectRowIndexes:[NSIndexSet indexSetWithIndex:selected] byExtendingSelection:NO];
        [_list scrollRowToVisible:selected];
    } else if (typing)
        [_list scrollRowToVisible:0];
    _sync = NO;
    if (!hits.empty()) [self redraw];
}
- (void)chooseFor:(NSInteger)target {
    auto &d = self.shelf->_desk;
    auto p = d.find((int)target);
    self.target = p ? target : 0;
    self.window.title = p ? @"更换桌宠" : @"添加桌宠";
    _confirm.title = p ? @"更换" : @"添加";
    _choice = p ? p->pick : d.memory("orbs");
    _search.stringValue = @"";
    [self filter:NO];
    front(self.window);
    [self.window makeFirstResponder:_list];
    [self.shelf wake];
}
- (void)refreshPreview {
    if (self.sample && !self.sample.hidden) [self redraw];
}
- (void)redraw {
    auto v = self.window.contentView;
    _choice.normalize();
    auto &style = _choice.style();
    _heading.stringValue = cocoa::text(style.name);
    _hint.stringValue =
        self.shelf->_desk.options.quiet ? @"已暂停动画，可在设置中恢复。" : cocoa::text(_choice.card().hint);
    BOOL variations = style.cards.size() > 1;
    BOOL members = _choice.selectable();
    [_variant removeFromSuperview];
    _variant = nil;
    if (variations) {
        auto names = [NSMutableArray array];
        for (auto &c : style.cards)
            [names addObject:cocoa::text(c.variant)];
        double w = std::min(470., 36. + 102. * style.cards.size());
        _variant = segments(v, names, NSMakeRect(500 - w * .5, members ? 119 : 95, w, 29), NO, self,
                            @selector(variantChanged:));
        _variant.selectedSegment = _choice.index();
        _variant.accessibilityLabel = @"造型";
    }
    _members.hidden = !members;
    if (members) {
        int count = _choice.optionCount();
        double width = count * (412. / 6.);
        _members.segmentCount = count;
        _members.frame = NSMakeRect(500. - width / 2., variations ? 78 : 95, width, 29);
        for (int i = 0; i < count; i++) {
            [_members setLabel:cocoa::text(_choice.optionLabel(i)) forSegment:i];
            [_members setSelected:show::selected(_choice, _choice.option(i)) forSegment:i];
        }
    }
    double pad = members && variations ? 0 : members || variations ? 19 : 52;
    [_hint setFrameOrigin:NSMakePoint(248, 165 - pad)];
    if (!self.sample) {
        self.sample = [[MDPet alloc] initWithFrame:NSMakeRect(252, 204, 496, 222)];
        self.sample.shelf = self.shelf;
        self.sample.preview = YES;
        [v addSubview:self.sample];
    }
    self.sample.frame = NSMakeRect(252, 204 - pad, 496, 222 + pad);
    [self.sample load:_choice];
    [self.shelf wake];
}
- (void)variantChanged:(NSSegmentedControl *)sender {
    if (sender.selectedSegment < 0) return;
    _choice.variant = int(sender.selectedSegment);
    [self redraw];
}
- (void)memberChanged:(NSSegmentedControl *)sender {
    // With selectAny, selectedSegment is the first active item on some
    // systems. Compare actual states to find the segment the user pressed.
    for (int i = 0; i < _choice.optionCount(); i++)
        if (bool([sender isSelectedForSegment:i]) != show::selected(_choice, _choice.option(i))) {
            show::select(_choice, _choice.option(i));
            break;
        }
    [self redraw];
}
- (void)openCard:(id)sender {
    [self.shelf cardsFor:_choice];
}
- (void)cancel:(id)sender {
    [self close];
}
- (void)confirm:(id)sender {
    if (!_confirm.enabled ||
        (sender == _list && (_list.clickedRow < 0 || _list.clickedRow >= NSInteger(_rows.size()) ||
                             !_rows[_list.clickedRow].item)))
        return;
    [self.shelf apply:_choice to:self.target];
    [self close];
}
- (void)windowWillClose:(NSNotification *)note {
    [self.sample cancelGrab];
    [self.sample removeFromSuperview];
    self.sample = nil;
    [self.shelf wake];
}
@end
