#import "../macos/Mayday.hpp"
#import "../macos/Layout.hpp"
#include <iostream>
#include <cassert>
namespace fs = std::filesystem;

@interface Ephemeral : NSUserDefaults
@property(nonatomic, copy) NSString *saved;
@end
@implementation Ephemeral
- (NSString *)stringForKey:(NSString *)key {
    return self.saved;
}
- (void)setObject:(id)value forKey:(NSString *)key {
    self.saved = value;
}
@end

static void pump(double delay = .045) {
    auto end = [NSDate dateWithTimeIntervalSinceNow:delay];
    while (end.timeIntervalSinceNow > 0) {
        auto e = [NSApp nextEventMatchingMask:NSEventMaskAny
                                    untilDate:end
                                       inMode:NSDefaultRunLoopMode
                                      dequeue:YES];
        if (e) [NSApp sendEvent:e];
        [NSApp updateWindows];
    }
}
static void picture(NSView *v, const fs::path &path) {
    if (path.parent_path().empty()) return;
    [v layoutSubtreeIfNeeded];
    [v displayIfNeeded];
    [CATransaction flush];
    auto c = cocoa::canvas(2 * NSWidth(v.bounds), 2 * NSHeight(v.bounds));
    CGContextScaleCTM(c.get(), 2, 2);
    if (![v isKindOfClass:MDPet.class]) {
        NSAppearanceName appearance = [v.effectiveAppearance
            bestMatchFromAppearancesWithNames:@[ NSAppearanceNameAqua, NSAppearanceNameDarkAqua ]];
        CGFloat gray = [appearance isEqualToString:NSAppearanceNameDarkAqua] ? .16 : .96;
        CGContextSetRGBFillColor(c.get(), gray, gray, gray, 1.);
        CGContextFillRect(c.get(), v.bounds);
    }
    [v.layer renderInContext:c.get()];
    cocoa::save(c.get(), path);
}
static NSButton *button(NSWindowController *c, NSString *title) {
    for (NSView *v in c.window.contentView.subviews)
        if ([v isKindOfClass:NSButton.class]) {
            auto b = (NSButton *)v;
            if ([b.title isEqualToString:title]) return b;
        }
    std::cerr << "Missing button " << title.UTF8String << "\n";
    std::abort();
}
static void invoke(NSControl *c) {
    assert([NSApp sendAction:c.action to:c.target from:c]);
}
static void menu(MDShelf *s, NSString *name, NSInteger id = 0) {
    auto m = id ? [s menuFor:id] : s.status.menu;
    if (!id) [s menuNeedsUpdate:m];
    auto i = [m indexOfItemWithTitle:name];
    assert(i >= 0);
    [m performActionForItemAtIndex:i];
}
static void pick(MDLibrary *picker, NSString *name) {
    NSTableView *list = [picker valueForKey:@"list"];
    for (NSInteger i = 0; i < list.numberOfRows; i++) {
        auto cell = (NSTableCellView *)[list viewAtColumn:0 row:i makeIfNecessary:YES];
        if ([cell.textField.stringValue isEqualToString:name]) {
            [list selectRowIndexes:[NSIndexSet indexSetWithIndex:i] byExtendingSelection:NO];
            [list scrollRowToVisible:i];
            pump(.025);
            return;
        }
    }
    std::cerr << "Missing style " << name.UTF8String << "\n";
    std::abort();
}
static NSEvent *mouse(NSWindow *w, NSEventType type, NSPoint p) {
    return [NSEvent mouseEventWithType:type
                              location:p
                         modifierFlags:0
                             timestamp:NSProcessInfo.processInfo.systemUptime
                          windowNumber:w.windowNumber
                               context:nil
                           eventNumber:1
                            clickCount:1
                              pressure:1.];
}
static void layouts() {
    for (NSRect a :
         {NSMakeRect(0, 45, 1280, 720), NSMakeRect(-1720, 20, 1720, 960), NSMakeRect(1620, -400, 720, 520)}) {
        std::vector<NSSize> all;
        for (int i = 0; i < 32; i++) {
            all.push_back(NSMakeSize(i % 4 == 0 ? 510 : 120, 170));
            auto boxes = layout::rowLayout(all, a);
            assert(boxes.size() == all.size());
            for (size_t n = 0; n < boxes.size(); n++) {
                assert(NSContainsRect(a, boxes[n]));
                for (size_t k = 0; k < n; k++)
                    assert(!NSIntersectsRect(boxes[n], boxes[k]));
            }
        }
    }
}
int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc < 2) return 2;
        layouts();
        auto output = argc > 2 ? fs::path(argv[2]) : fs::path{};
        if (argc > 2) fs::create_directories(output);
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
        [NSApp finishLaunching];
        if (!NSScreen.screens.count) {
            std::cerr << "WindowServer required\n";
            return 2;
        }
        Ephemeral *prefs = [Ephemeral new];
        auto desk = [MDShelf new];
        [desk startWithMedia:@(argv[1]) defaults:prefs];
        pump();
        assert(desk.panels.count == 1 && !desk.picker && desk.status.button.image.isTemplate);
        assert(desk.status.menu.itemArray.count == 8);
        assert([desk.status.menu.itemArray.firstObject.title isEqualToString:@"更换桌宠…"]);
        assert(desk.status.button.image.size.width == 21.);
        NSPanel *w = desk.panels[@1];
        auto v = (MDPet *)w.contentView;
        assert(v->_performance->selection().members == 1 && w.visible);
        picture(v, output / "first.png");
        auto strain = v->_performance->layers().front().matrix.d;
        pump(.19);
        std::cout << "panel visible " << int(w.visible) << " occlusion " << unsigned(w.occlusionState)
                  << " breathing delta " << (v->_performance->layers().front().matrix.d - strain)
                  << std::endl;
        assert(strain != v->_performance->layers().front().matrix.d);
        auto power = [&](NSNotificationName kind) {
            [desk powerChanged:[NSNotification notificationWithName:kind object:nil]];
        };
        power(NSWorkspaceScreensDidSleepNotification);
        power(NSWorkspaceSessionDidResignActiveNotification);
        double stopped = v->_performance->layers().front().matrix.d;
        pump(.085);
        power(NSWorkspaceScreensDidWakeNotification);
        pump(.06);
        assert(stopped == v->_performance->layers().front().matrix.d);
        power(NSWorkspaceSessionDidBecomeActiveNotification);
        pump(.09);
        assert(stopped != v->_performance->layers().front().matrix.d);
        auto anchor = NSMakePoint(NSMidX(v.bounds), NSMidY(v.bounds));
        [v tick:.02 cursor:[w convertPointToScreen:anchor]];
        assert(!w.ignoresMouseEvents);
        [v tick:.02 cursor:[w convertPointToScreen:NSZeroPoint]];
        assert(w.ignoresMouseEvents);
        [v tick:.02 cursor:[w convertPointToScreen:anchor]];
        [v mouseDown:mouse(w, NSEventTypeLeftMouseDown, anchor)];
        [v mouseUp:mouse(w, NSEventTypeLeftMouseUp, anchor)];
        assert(!v.pressed);
        auto orig = w.frame;
        [v mouseDown:mouse(w, NSEventTypeLeftMouseDown, anchor)];
        NSPoint destination = NSMakePoint(anchor.x - 185, anchor.y + 110);
        [v mouseDragged:mouse(w, NSEventTypeLeftMouseDragged, destination)];
        [v mouseUp:mouse(w, NSEventTypeLeftMouseUp, anchor)];
        assert(desk->_desk.find(1)->placed && std::abs(NSMinX(w.frame) - NSMinX(orig) + 185) < 2.);
        menu(desk, @"更换桌宠…");
        pump();
        auto picker = desk.picker;
        assert(picker.window.visible && picker.target == 1);
        picker.window.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
        pump();
        picture(picker.window.contentView, output / "library.png");
        NSSegmentedControl *variant = [picker valueForKey:@"variant"];
        variant.selectedSegment = 1;
        invoke(variant);
        assert(picker->_choice.card().key == "future");
        variant = [picker valueForKey:@"variant"];
        variant.selectedSegment = 2;
        invoke(variant);
        assert(!picker->_choice.selectable() && picker->_choice.card().key == "golden");
        NSSearchField *search = [picker valueForKey:@"search"];
        auto filter = [&](NSString *query) {
            search.stringValue = query;
            [picker
                controlTextDidChange:[NSNotification notificationWithName:NSControlTextDidChangeNotification
                                                                   object:search]];
            pump(.04);
        };
        filter(@"校服");
        assert(picker->_choice.card().key == "school");
        filter(@"Love");
        assert(picker->_choice.card().key == "stadium" && picker->_choice.selectable());
        [picker.sample performAt:{412., 300.}];
        for (int i = 0; i < 90; i++)
            picker.sample->_performance->advance(1. / 60.);
        [picker.sample updatePose];
        picture(picker.window.contentView, output / "search-love.png");
        auto &showtime = *picker.sample->_performance;
        for (int j = 0; j < 4; j++) {
            double x = showtime.width() * .5 + (j - 1.5) * (showtime.width() - 68.) * .25;
            [picker.sample performAt:{x, 145.}];
            for (int k = 0; k < 17; ++k)
                showtime.advance(1. / 60.);
        }
        for (int k = 0; k < 15; ++k)
            showtime.advance(1. / 60.);
        int letters = 0;
        for (const auto &part : showtime.layers())
            if (part.name == "gold" && part.alpha > .85) ++letters;
        assert(letters == 4);
        [picker.sample updatePose];
        picture(picker.window.contentView, output / "love-hearts.png");
        filter(@"倔强卜");
        assert(picker->_choice.card().key == "blue");
        filter(@"金色小台");
        auto trio = (NSSegmentedControl *)[picker valueForKey:@"members"];
        assert(picker->_choice.card().key == "giant" && picker->_choice.members == 7 &&
               trio.segmentCount == 4);
        NSArray<NSString *> *labels = @[ @"三人", @"怪兽", @"阿信", @"石头" ];
        for (NSInteger i = 0; i < trio.segmentCount; i++)
            assert([[trio labelForSegment:i] isEqualToString:labels[i]]);
        picture(picker.window.contentView, output / "search-trio.png");
        for (auto segment : {2, 3, 0}) {
            [trio setSelected:YES forSegment:segment];
            invoke(trio);
            assert(picker->_choice.members == (segment == 2 ? 1 : segment == 3 ? 5 : 7));
        }
        filter(@"红色跑车");
        assert(picker->_choice.card().key == "roadster" && !picker->_choice.selectable());
        picture(picker.window.contentView, output / "search-roadster.png");
        filter(@"飞天巴士");
        trio = (NSSegmentedControl *)[picker valueForKey:@"members"];
        assert(picker->_choice.card().key == "express" && trio.segmentCount == 6 &&
               picker->_choice.members == 31);
        assert([[trio labelForSegment:0] isEqualToString:@"全员"] &&
               [[trio labelForSegment:5] isEqualToString:@"冠佑"]);
        filter(@"小玫瑰");
        assert(picker->_choice.card().key == "srrose" && !picker->_choice.selectable());
        filter(@"七号公园");
        assert(picker->_choice.card().key == "park");
        assert([[picker valueForKey:@"variant"] segmentCount] == 2);
        picture(picker.window.contentView, output / "search-park.png");
        filter(@"找不到我");
        assert(![[picker valueForKey:@"confirm"] isEnabled] && picker.sample.hidden);
        filter(@"青苹果");
        assert(!picker.sample.hidden && picker->_choice.card().key == "apple" &&
               [[picker valueForKey:@"confirm"] isEnabled]);
        filter(@"");
        pick(picker, @"环场时刻");
        assert(picker->_choice.members == 31);
        auto members = (NSSegmentedControl *)[picker valueForKey:@"members"];
        [members setSelected:YES forSegment:1];
        invoke(members);
        assert(picker->_choice.members == 1);
        [members setSelected:YES forSegment:2];
        invoke(members);
        assert(picker->_choice.members == 3);
        picker.window.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
        pump();
        picture(picker.window.contentView, output / "bus.png");
        invoke(button(picker, @"看名片"));
        pump();
        assert(desk.album.window.visible);
        picture(desk.album.window.contentView, output / "card.png");
        invoke(button(desk.album, @"下一张"));
        invoke(button(desk.album, @"上一张"));
        [desk.album close];
        invoke(button(picker, @"更换"));
        pump();
        assert(desk.panels.count == 1 && desk->_desk.find(1)->pick.members == 3);
        assert(v->_performance->selection().id == "bus" && !picker.sample);
        [v accessibilityPerformPress];
        pump(.16);
        assert(v->_performance->age() < .6);
        assert(v->_performance->age() > .03);
        menu(desk, @"添加桌宠…");
        pump();
        assert(!picker.target);
        pick(picker, @"卜卜和兔兔");
        invoke(button(picker, @"添加"));
        assert(desk.panels.count == 2);
        assert(!NSIntersectsRect(w.frame, desk.panels[@2].frame));
        menu(desk, @"设置…");
        pump();
        auto settings = desk.settings;
        picture(settings.window.contentView, output / "settings.png");
        auto above = button(settings, @"始终显示在其他窗口上方");
        above.state = 0;
        invoke(above);
        assert(w.level == NSNormalWindowLevel);
        // Finish the earlier drive before checking a second tap with pinning off.
        for (int i = 0; i < 65; i++)
            [v tick:.08 cursor:NSEvent.mouseLocation];
        assert(v->_performance->age() >= 9.);
        pump(.18);
        [v accessibilityPerformPress];
        pump(.21);
        assert(v->_performance->age() > .03 && v->_performance->age() < .6);
        above.state = 1;
        invoke(above);
        assert(w.level == NSFloatingWindowLevel);
        auto pass = button(settings, @"让鼠标穿过桌宠");
        pass.state = 1;
        invoke(pass);
        assert(w.ignoresMouseEvents);
        pass.state = 0;
        invoke(pass);
        [v tick:.04 cursor:[w convertPointToScreen:NSMakePoint(NSMidX(v.bounds), NSHeight(v.bounds) * .3)]];
        assert(!desk->_desk.options.pass);
        auto scale = (NSSlider *)[settings valueForKey:@"scale"];
        scale.intValue = 145;
        invoke(scale);
        assert(desk->_desk.options.scale == 145);
        assert(std::abs(w.frame.size.height - v->_performance->desiredHeight() * 1.45) < 1.);
        scale.intValue = 100;
        invoke(scale);
        auto pause = button(settings, @"暂停动画");
        pause.state = 1;
        invoke(pause);
        pump();
        assert(v->_performance->age() >= 9.);
        pause.state = 0;
        invoke(pause);
        invoke(button(settings, @"沿桌面底部排好"));
        assert(!desk->_desk.find(1)->placed);
        invoke(button(settings, @"完成"));
        menu(desk, @"暂时隐藏");
        assert(!w.visible);
        menu(desk, @"重新显示");
        assert(w.visible);
        menu(desk, @"只留这个", 2);
        assert(desk.panels.count == 1 && desk.focused == 2);
        auto state = show::restore(prefs.saved.UTF8String);
        assert(state.pets.front().pick.id == "garden");
        menu(desk, @"添加桌宠…");
        pump();
        for (auto &style : show::catalog())
            @autoreleasepool {
                pick(picker, cocoa::text(style.name));
                assert(picker->_choice.id == style.id && picker.sample->_performance->layers().size());
                for (int i = 0; i < int(style.cards.size()); i++) {
                    if (style.cards.size() > 1) {
                        variant = (NSSegmentedControl *)[picker valueForKey:@"variant"];
                        variant.selectedSegment = i;
                        invoke(variant);
                    }
                    assert(picker->_choice.index() == i &&
                           picker.sample->_performance->selection().index() == i);
                    [picker.sample accessibilityPerformPress];
                    auto screen = [picker.window
                        convertPointToScreen:[picker.sample convertPoint:NSMakePoint(166, 90) toView:nil]];
                    for (int j = 0; j < 38; j++)
                        [picker.sample tick:.052 cursor:screen];
                    if (style.cards[i].key == "blue" || style.cards[i].key == "school" ||
                        style.cards[i].key == "express" || style.cards[i].key == "stadium" ||
                        style.cards[i].key == "apple") {
                        pump(.04);
                        picture(picker.window.contentView, output / (style.cards[i].key + "-in-picker.png"));
                    }
                    assert(picker.sample.layer.sublayers.count >=
                           picker.sample->_performance->layers().size());
                }
            }
        invoke(button(picker, @"取消"));
        assert(desk.panels.count == 1);
        auto cached = show::encode(desk->_desk);
        [desk applicationWillTerminate:[NSNotification
                                           notificationWithName:NSApplicationWillTerminateNotification
                                                         object:NSApp]];
        assert(show::encode(show::restore(prefs.saved.UTF8String)) == cached);
        std::cout << "Mac native controls, drag, click-through, menu, album, layout and state passed\n";
        return 0;
    }
}
