#import "Controls.hpp"
using namespace controls;

@implementation MDSettings {
    NSSlider *_scale;
    NSTextField *_percent;
    NSButton *_above, *_through, *_paused, *_shelf;
}
@synthesize shelf = _owner;
- (NSButton *)check:(NSString *)name y:(double)y {
    auto b = [NSButton checkboxWithTitle:name target:self action:@selector(change:)];
    b.frame = NSMakeRect(25, y, 370, 25);
    [self.window.contentView addSubview:b];
    return b;
}
- (instancetype)initWithShelf:(MDShelf *)owner {
    if (!(self = [super initWithWindow:window(@"五月之约设置", 406, 334)])) return nil;
    self.shelf = owner;
    auto v = self.window.contentView;
    label(v, @"桌宠大小", NSMakeRect(26, 279, 76, 24), 13, NSFontWeightMedium);
    _scale = [NSSlider sliderWithValue:100 minValue:50 maxValue:200 target:self action:@selector(change:)];
    _scale.frame = NSMakeRect(108, 278, 202, 27);
    _scale.continuous = YES;
    _scale.accessibilityLabel = @"桌宠大小";
    [v addSubview:_scale];
    _percent = label(v, @"", NSMakeRect(313, 279, 65, 24));
    _percent.alignment = NSTextAlignmentRight;
    _above = [self check:@"始终显示在其他窗口上方" y:233];
    _paused = [self check:@"暂停动画" y:196];
    _shelf = [self check:@"显示「坐在舞台边」的底座" y:159];
    _through = [self check:@"让鼠标穿过桌宠" y:122];
    label(v, @"开启后可从菜单栏的圆脸图标恢复拖动和点击。", NSMakeRect(45, 95, 346, 23), 12,
          NSFontWeightRegular, YES);
    line(v, NSMakeRect(24, 74, 358, 1));
    button(v, @"沿桌面底部排好", NSMakeRect(18, 20, 143, 34), self, @selector(align:));
    auto done = button(v, @"完成", NSMakeRect(300, 20, 88, 34), self, @selector(finish:));
    done.keyEquivalent = @"\r";
    return self;
}
- (void)present {
    auto &o = self.shelf->_desk.options;
    _scale.integerValue = o.scale;
    _percent.stringValue = [NSString stringWithFormat:@"%d%%", o.scale];
    _above.state = o.top;
    _through.state = o.pass;
    _paused.state = o.quiet;
    _shelf.state = o.stand;
    front(self.window);
}
- (void)change:(id)sender {
    auto &o = self.shelf->_desk.options;
    o.scale = 5 * int(round(_scale.doubleValue / 5.));
    o.validate();
    _percent.stringValue = [NSString stringWithFormat:@"%d%%", o.scale];
    o.top = _above.state == NSControlStateValueOn;
    o.pass = _through.state == NSControlStateValueOn;
    o.quiet = _paused.state == NSControlStateValueOn;
    o.stand = _shelf.state == NSControlStateValueOn;
    [self.shelf layout];
    [self.shelf save];
    if (sender == _paused || sender == _shelf) [self.shelf.picker refreshPreview];
}
- (void)align:(id)sender {
    [self.shelf realign:sender];
}
- (void)finish:(id)sender {
    [self close];
}
@end

@implementation MDAlbum {
    NSImageView *_art;
    NSTextField *_count;
    int _page;
}
- (instancetype)initWithShelf:(MDShelf *)owner {
    if (!(self = [super initWithWindow:window(@"场景名片", 720, 416)])) return nil;
    self.shelf = owner;
    auto v = self.window.contentView;
    _art = [[NSImageView alloc] initWithFrame:NSMakeRect(0, 56, 720, 360)];
    _art.imageScaling = NSImageScaleProportionallyUpOrDown;
    [v addSubview:_art];
    button(v, @"查看出处", NSMakeRect(12, 11, 108, 32), self, @selector(source:));
    auto prev = button(v, @"上一张", NSMakeRect(520, 11, 94, 32), self, @selector(before:));
    auto next = button(v, @"下一张", NSMakeRect(614, 11, 94, 32), self, @selector(after:));
    prev.keyEquivalent = [NSString stringWithFormat:@"%C", (unichar)NSLeftArrowFunctionKey];
    next.keyEquivalent = [NSString stringWithFormat:@"%C", (unichar)NSRightArrowFunctionKey];
    prev.keyEquivalentModifierMask = next.keyEquivalentModifierMask = 0;
    _count = label(v, @"", NSMakeRect(290, 15, 140, 23), 13, NSFontWeightRegular, YES);
    _count.alignment = NSTextAlignmentCenter;
    return self;
}
- (void)showPage:(int)index {
    _page = show::turn(index, 0);
    auto &card = show::album()[_page].card();
    _art.image = image(self.shelf, "cards", card.key + ".jpg");
    _art.accessibilityLabel =
        [NSString stringWithFormat:@"%@。%@", cocoa::text(card.title), cocoa::text(card.story)];
    _count.stringValue = [NSString stringWithFormat:@"%d / %zu", _page + 1, show::album().size()];
    front(self.window);
}
- (void)source:(id)sender {
    auto url = [NSURL URLWithString:cocoa::text(show::album()[_page].card().source)];
    if ([url.scheme isEqualToString:@"https"]) [NSWorkspace.sharedWorkspace openURL:url];
}
- (void)before:(id)sender {
    [self showPage:_page - 1];
}
- (void)after:(id)sender {
    [self showPage:_page + 1];
}
@end
