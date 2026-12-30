#import "Mayday.hpp"
#import "Layout.hpp"
#import "../artwork/icon/Pink.hpp"

static NSString *const desktopKey = @"Mayday.Desktop.v1";
static NSScreen *displayAt(NSPoint p) {
    NSScreen *best = NSScreen.screens.firstObject;
    double distance = INFINITY;
    for (NSScreen *screen in NSScreen.screens) {
        auto b = screen.frame;
        auto d = std::hypot(p.x - layout::clamp(p.x, NSMinX(b), NSMaxX(b)),
                            p.y - layout::clamp(p.y, NSMinY(b), NSMaxY(b)));
        if (d < distance) {
            best = screen;
            distance = d;
        }
    }
    return best;
}
static NSMenuItem *action(NSMenu *menu, NSString *title, id owner, SEL selector, NSInteger tag = 0,
                          NSString *key = @"") {
    NSMenuItem *item = [menu addItemWithTitle:title action:selector keyEquivalent:key];
    item.target = owner;
    item.tag = tag;
    return item;
}
static void divider(NSMenu *menu) {
    [menu addItem:NSMenuItem.separatorItem];
}

@implementation MDShelf {
    NSTimer *_timer;
    double _stamp;
    NSInteger _rate;
    BOOL _standing, _screensAsleep, _sessionInactive;
}
- (void)applicationDidFinishLaunching:(NSNotification *)note {
    @try {
        try {
            auto folder = [NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"media"];
            [self startWithMedia:folder defaults:NSUserDefaults.standardUserDefaults];
        } catch (const std::exception &) {
            @throw [NSException exceptionWithName:@"ArtworkError"
                                           reason:@"请检查应用是否完整。"
                                         userInfo:nil];
        }
    } @catch (NSException *exception) {
        auto alert = [NSAlert new];
        alert.messageText = @"五月之约无法启动";
        alert.informativeText = @"桌宠图像或界面载入失败，请从完整的应用包重新打开。";
        [alert runModal];
        [NSApp terminate:nil];
    }
}
- (void)startWithMedia:(NSString *)path defaults:(NSUserDefaults *)preferences {
    _media = path.fileSystemRepresentation;
    _library = std::make_unique<show::Library>(_media, cocoa::decode);
    self.preferences = preferences;
    NSString *encoded = [preferences stringForKey:desktopKey];
    _desk = show::restore(encoded.UTF8String ?: "");
    self.panels = [NSMutableDictionary dictionary];
    self.focused = _desk.pets.front().id;
    self.status = [NSStatusBar.systemStatusBar statusItemWithLength:NSSquareStatusItemLength];
    self.status.button.image = pink::statusIcon();
    self.status.button.toolTip = @"五月之约";
    self.status.button.accessibilityLabel = @"五月之约";
    auto menu = [[NSMenu alloc] initWithTitle:@"五月之约"];
    menu.delegate = self;
    self.status.menu = menu;
    [self menuNeedsUpdate:menu];
    NSMenu *main = [NSMenu new];
    auto app = [main addItemWithTitle:@"五月之约" action:nil keyEquivalent:@""];
    auto commands = [[NSMenu alloc] initWithTitle:@"五月之约"];
    app.submenu = commands;
    action(commands, @"设置…", self, @selector(showSettings:), 0, @",");
    action(commands, @"关闭窗口", nil, @selector(performClose:), 0, @"w");
    divider(commands);
    action(commands, @"退出五月之约", NSApp, @selector(terminate:), 0, @"q");
    NSApp.mainMenu = main;
    auto center = NSWorkspace.sharedWorkspace.notificationCenter;
    for (NSString *name in @[
             NSWorkspaceScreensDidSleepNotification, NSWorkspaceScreensDidWakeNotification,
             NSWorkspaceSessionDidResignActiveNotification, NSWorkspaceSessionDidBecomeActiveNotification
         ]) {
        [center addObserver:self selector:@selector(powerChanged:) name:name object:nil];
    }
    [self layout];
    [self save];
}
- (void)powerChanged:(NSNotification *)note {
    if ([note.name isEqualToString:NSWorkspaceScreensDidSleepNotification]) _screensAsleep = YES;
    if ([note.name isEqualToString:NSWorkspaceScreensDidWakeNotification]) _screensAsleep = NO;
    if ([note.name isEqualToString:NSWorkspaceSessionDidResignActiveNotification]) _sessionInactive = YES;
    if ([note.name isEqualToString:NSWorkspaceSessionDidBecomeActiveNotification]) _sessionInactive = NO;
    if (_screensAsleep || _sessionInactive) {
        for (NSNumber *key in self.panels)
            [(MDPet *)self.panels[key].contentView cancelGrab];
        [self.picker.sample cancelGrab];
        [self schedule:0];
    } else
        [self wake];
}
- (void)save {
    if (self.preferences && self.panels)
        [self.preferences setObject:cocoa::text(show::encode(_desk)) forKey:desktopKey];
}
- (void)applicationWillTerminate:(NSNotification *)note {
    [NSWorkspace.sharedWorkspace.notificationCenter removeObserver:self];
    [self save];
    [_timer invalidate];
    _timer = nil;
    if (self.status) [NSStatusBar.systemStatusBar removeStatusItem:self.status];
    self.status = nil;
}
- (void)applicationDidChangeScreenParameters:(NSNotification *)note {
    if (!self.panels) return;
    [self layout];
    [self save];
}
- (BOOL)applicationShouldHandleReopen:(NSApplication *)app hasVisibleWindows:(BOOL)visible {
    if (!self.panels) return YES;
    if (_desk.hidden) {
        [self toggle:nil];
        return NO;
    }
    [self choose:self.focused];
    return NO;
}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)app {
    return NO;
}
- (void)schedule:(NSInteger)rate {
    if (_rate == rate && (!rate || _timer.valid)) return;
    [_timer invalidate];
    _timer = nil;
    _rate = rate;
    if (!rate) return;
    _timer = [NSTimer timerWithTimeInterval:1. / rate
                                     target:self
                                   selector:@selector(tick:)
                                   userInfo:nil
                                    repeats:YES];
    _timer.tolerance = rate < 30 ? .004 : .0006;
    [NSRunLoop.mainRunLoop addTimer:_timer forMode:NSRunLoopCommonModes];
}
- (void)wake {
    if (_screensAsleep || _sessionInactive) return;
    if (!_rate) _stamp = CACurrentMediaTime();
    [self schedule:60];
}
- (void)tick:(NSTimer *)timer {
    double now = CACurrentMediaTime(), dt = std::clamp(now - _stamp, 0., .085);
    _stamp = now;
    NSPoint cursor = NSEvent.mouseLocation;
    BOOL fast = NO, visible = NO, foreground = NO;
    if (!_desk.hidden)
        for (NSNumber *key in self.panels) {
            NSPanel *w = self.panels[key];
            MDPet *p = (MDPet *)w.contentView;
            // Nonactivating panels can report occlusion when the artwork is
            // visible. Throttle background breathing, but keep hit testing live.
            if (!w.visible) continue;
            visible = YES;
            foreground |= _desk.options.top || (w.occlusionState & NSWindowOcclusionStateVisible) ||
                          p.pressed || NSPointInRect(cursor, w.frame);
            fast |= [p tick:dt cursor:cursor];
        }
    if (self.picker.sample && !self.picker.sample.hidden && self.picker.window.visible) {
        visible = foreground = YES;
        fast |= [self.picker.sample tick:dt cursor:cursor];
    }
    NSInteger idle = foreground ? 24 : 12;
    [self schedule:!visible ? (_desk.hidden ? 0 : 4) : fast ? 60 : _desk.options.quiet ? 15 : idle];
}
- (NSPanel *)panelFor:(const show::Pet &)entry {
    auto rect = NSMakeRect(0, 0, 110, 110);
    auto view = [[MDPet alloc] initWithFrame:rect];
    view.shelf = self;
    view.number = entry.id;
    auto w =
        [[NSPanel alloc] initWithContentRect:rect
                                   styleMask:NSWindowStyleMaskBorderless | NSWindowStyleMaskNonactivatingPanel
                                     backing:NSBackingStoreBuffered
                                       defer:NO];
    w.opaque = NO;
    w.backgroundColor = NSColor.clearColor;
    w.hasShadow = NO;
    w.hidesOnDeactivate = NO;
    w.releasedWhenClosed = NO;
    w.animationBehavior = NSWindowAnimationBehaviorNone;
    w.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces |
                           NSWindowCollectionBehaviorFullScreenAuxiliary |
                           NSWindowCollectionBehaviorIgnoresCycle;
    w.contentView = view;
    w.movable = NO;
    w.movableByWindowBackground = NO;
    self.panels[@(entry.id)] = w;
    return w;
}
- (void)layout {
    if (!NSScreen.screens.count) return;
    for (NSNumber *key in self.panels.allKeys)
        if (!_desk.find(key.intValue)) {
            [self.panels[key] close];
            [self.panels removeObjectForKey:key];
        }
    std::vector<NSSize> sizes;
    for (auto &entry : _desk.pets) {
        auto w = self.panels[@(entry.id)] ?: [self panelFor:entry];
        MDPet *v = (MDPet *)w.contentView;
        if (!v->_performance || !show::sameChoice(v->_performance->selection(), entry.pick) ||
            (entry.pick.id == "band" && _standing != _desk.options.stand))
            [v load:entry.pick];
        [v cancelGrab];
        w.title = cocoa::text(entry.pick.label());
        w.level = _desk.options.top ? NSFloatingWindowLevel : NSNormalWindowLevel;
        w.ignoresMouseEvents = _desk.options.pass;
        if (!entry.placed) sizes.push_back(v.goal);
    }
    _standing = _desk.options.stand;
    NSRect work = NSScreen.screens.firstObject.visibleFrame;
    auto automatic = layout::rowLayout(sizes, work);
    size_t n = 0;
    std::vector<NSRect> occupied;
    for (bool manual : {true, false})
        for (auto &entry : _desk.pets)
            if (manual == entry.placed) {
                NSPanel *w = self.panels[@(entry.id)];
                MDPet *view = (MDPet *)w.contentView;
                NSRect rect;
                if (manual) {
                    auto base = NSMakePoint(entry.position.x, entry.position.y);
                    rect = layout::place(view.goal, base, displayAt(base).visibleFrame);
                } else {
                    rect = automatic.at(n++);
                    auto free = layout::freeSpot(rect, work, occupied);
                    if (!NSIsEmptyRect(free)) rect = free;
                }
                occupied.push_back(rect);
                [w setFrame:rect display:NO animate:NO];
                [view updatePose];
                if (_desk.hidden)
                    [w orderOut:nil];
                else {
                    if (!w.visible) [w orderFrontRegardless];
                    // Pause and click-through are synchronous even under a covering window.
                    [view tick:0. cursor:NSEvent.mouseLocation];
                }
            }
    if (!_desk.find(int(self.focused))) self.focused = _desk.pets.empty() ? 0 : _desk.pets.front().id;
    [self wake];
}
- (void)drop:(MDPet *)view {
    auto p = _desk.find((int)view.number);
    if (!p) return;
    auto f = view.window.frame;
    auto area = (view.window.screen ?: displayAt(layout::base(f))).visibleFrame;
    NSRect rect = layout::place(f.size, layout::base(f), area, true);
    [view.window setFrame:rect display:NO animate:NO];
    auto anchor = layout::base(rect);
    p->position = {anchor.x, anchor.y};
    p->placed = true;
    [self save];
}
- (void)realign:(id)sender {
    _desk.align();
    [self layout];
    [self save];
}
- (void)apply:(show::Pick)pick to:(NSInteger)number {
    self.focused = _desk.put(pick, int(number));
    [self layout];
    [self save];
}
- (void)choose:(NSInteger)number {
    if (!self.picker) self.picker = [[MDLibrary alloc] initWithShelf:self];
    [self.picker chooseFor:number];
}
- (void)replace:(NSMenuItem *)sender {
    [self choose:sender.tag];
}
- (void)add:(id)sender {
    [self choose:0];
}
- (void)showSettings:(id)sender {
    if (!self.settings) self.settings = [[MDSettings alloc] initWithShelf:self];
    [self.settings present];
}
- (void)cardsFor:(show::Pick)pick {
    if (!self.album) self.album = [[MDAlbum alloc] initWithShelf:self];
    [self.album showPage:show::page(pick)];
}
- (void)card:(NSMenuItem *)sender {
    auto p = _desk.find((int)sender.tag);
    [self cardsFor:p ? p->pick : show::Pick{}];
}
- (void)remove:(NSMenuItem *)sender {
    if (_desk.pets.size() <= 1) {
        [self toggle:nil];
        return;
    }
    if (self.picker.target == sender.tag) [self.picker close];
    _desk.remove(int(sender.tag));
    [self layout];
    [self save];
}
- (void)keep:(NSMenuItem *)sender {
    if (self.picker.target && self.picker.target != sender.tag) [self.picker close];
    _desk.solo(int(sender.tag));
    [self layout];
    [self save];
}
- (void)toggle:(id)sender {
    _desk.hidden = !_desk.hidden;
    [self layout];
}
- (NSMenu *)menuFor:(NSInteger)number {
    auto menu = [NSMenu new];
    action(menu, @"更换桌宠…", self, @selector(replace:), number);
    action(menu, @"场景名片…", self, @selector(card:), number);
    divider(menu);
    if (_desk.pets.size() > 1) {
        action(menu, @"只留这个", self, @selector(keep:), number);
        action(menu, @"收起这个", self, @selector(remove:), number);
    } else
        action(menu, @"暂时隐藏", self, @selector(toggle:));
    action(menu, @"设置…", self, @selector(showSettings:));
    return menu;
}
- (void)menuNeedsUpdate:(NSMenu *)menu {
    [menu removeAllItems];
    if (_desk.pets.size() > 1) {
        auto item = [menu addItemWithTitle:@"更换桌宠" action:nil keyEquivalent:@""];
        auto select = [NSMenu new];
        for (auto &entry : _desk.pets)
            action(select, cocoa::text(entry.pick.label()), self, @selector(replace:), entry.id);
        item.submenu = select;
    } else
        action(menu, @"更换桌宠…", self, @selector(replace:), self.focused);
    action(menu, @"添加桌宠…", self, @selector(add:));
    action(menu, @"场景名片…", self, @selector(card:), self.focused);
    divider(menu);
    action(menu, _desk.hidden ? @"重新显示" : @"暂时隐藏", self, @selector(toggle:));
    action(menu, @"设置…", self, @selector(showSettings:), 0, @",");
    divider(menu);
    action(menu, @"退出五月之约", NSApp, @selector(terminate:), 0, @"q");
}
@end
