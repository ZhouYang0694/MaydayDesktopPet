#pragma once
#import "Mayday.hpp"
namespace controls {
inline NSWindow *window(NSString *title, double width, double height) {
    auto win = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, width, height)
                                           styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable
                                             backing:NSBackingStoreBuffered
                                               defer:NO];
    win.title = title;
    win.releasedWhenClosed = NO;
    win.collectionBehavior = NSWindowCollectionBehaviorMoveToActiveSpace;
    win.level = NSFloatingWindowLevel + 1;
    [win center];
    return win;
}
inline void front(NSWindow *w) {
    if (@available(macOS 14.0, *))
        [NSApp activate];
    else
        [NSApp activateIgnoringOtherApps:YES];
    if (!w.screen) [w center];
    [w makeKeyAndOrderFront:nil];
}
inline NSTextField *label(NSView *v, NSString *name, NSRect frame, double size = 13.,
                          NSFontWeight weight = NSFontWeightRegular, BOOL muted = NO) {
    auto f = [NSTextField labelWithString:name];
    f.frame = frame;
    f.font = [NSFont systemFontOfSize:size weight:weight];
    if (muted) f.textColor = NSColor.secondaryLabelColor;
    f.lineBreakMode = NSLineBreakByTruncatingTail;
    [v addSubview:f];
    return f;
}
inline NSButton *button(NSView *v, NSString *name, NSRect frame, id target, SEL handler) {
    auto b = [NSButton buttonWithTitle:name target:target action:handler];
    b.frame = frame;
    [v addSubview:b];
    return b;
}
inline NSBox *line(NSView *v, NSRect frame) {
    auto rule = [[NSBox alloc] initWithFrame:frame];
    rule.boxType = NSBoxSeparator;
    [v addSubview:rule];
    return rule;
}
inline NSSegmentedControl *segments(NSView *v, NSArray<NSString *> *items, NSRect frame, BOOL multi,
                                    id target, SEL action) {
    auto c = [NSSegmentedControl
        segmentedControlWithLabels:items
                      trackingMode:multi ? NSSegmentSwitchTrackingSelectAny : NSSegmentSwitchTrackingSelectOne
                            target:target
                            action:action];
    c.segmentDistribution = NSSegmentDistributionFillEqually;
    c.frame = frame;
    [v addSubview:c];
    return c;
}
inline NSImage *image(const MDShelf *shelf, const char *folder, const std::string &name) {
    auto file = shelf->_media / folder / name;
    return [[NSImage alloc] initWithContentsOfFile:@(file.c_str())];
}
} // namespace controls
