#import "Mayday.hpp"

@implementation MDPet {
    NSMutableArray<CALayer *> *_parts;
    NSPoint _start, _offset, _anchor;
    BOOL _resting;
    struct Pose {
        const show::Texture *texture = nullptr;
        CGAffineTransform transform = CGAffineTransformIdentity;
        CGPoint point{};
        float opacity = -1;
    };
    std::vector<Pose> _last;
}
- (BOOL)isOpaque {
    return NO;
}
- (BOOL)acceptsFirstMouse:(NSEvent *)event {
    return YES;
}
- (BOOL)isAccessibilityElement {
    return YES;
}
- (NSString *)accessibilityRole {
    return NSAccessibilityButtonRole;
}
- (NSString *)accessibilityLabel {
    return _performance ? cocoa::text(_performance->selection().label()) : @"五月之约";
}
- (NSString *)accessibilityHelp {
    if (!_performance) return nil;
    NSString *hint = cocoa::text(_performance->selection().card().hint);
    return self.preview ? hint : [hint stringByAppendingString:@"拖动来摆放，右键可以更换或收起。"];
}
- (BOOL)accessibilityPerformPress {
    if (!_performance) return NO;
    [self performAt:{_performance->width() * .5, _performance->height() * .52}];
    return YES;
}
- (BOOL)accessibilityPerformShowMenu {
    if (self.preview) return NO;
    auto menu = [self.shelf menuFor:self.number];
    [menu popUpMenuPositioningItem:nil
                        atLocation:NSMakePoint(NSMidX(self.bounds), NSMidY(self.bounds))
                            inView:self];
    return YES;
}
- (void)load:(show::Pick)pick {
    auto &d = self.shelf->_desk;
    auto next = std::make_unique<show::Scene>(*self.shelf->_library, pick, d.options.stand);
    [self cancelGrab];
    _resting = NO;
    self.wantsLayer = YES;
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    for (CALayer *layer in _parts)
        [layer removeFromSuperlayer];
    _parts = [NSMutableArray new];
    _last.clear();
    _performance = std::move(next);
    [CATransaction commit];
    [self updatePose];
}
- (NSSize)goal {
    double height = _performance->desiredHeight() * self.shelf->_desk.options.scale / 100.;
    return NSMakeSize(round(height * _performance->aspect()), round(height));
}
- (double)scale {
    return std::max(.0001, std::min(NSWidth(self.bounds) / _performance->width(),
                                    NSHeight(self.bounds) / _performance->height()));
}
- (show::Point)local:(NSPoint)p {
    double s = [self scale];
    return {(p.x - NSMidX(self.bounds)) / s + _performance->width() * .5,
            (NSMidY(self.bounds) - p.y) / s + _performance->height() * .5};
}
- (void)setFrameSize:(NSSize)size {
    [super setFrameSize:size];
    if (_performance) [self updatePose];
}
// The layer contents are immutable cut-outs. Only their transforms and
// opacity change during a gesture, including on a Retina display.
- (void)updatePose {
    auto &scene = *_performance;
    auto &pose = scene.layers();
    double s = [self scale];
    NSRect box = self.bounds;
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    while (_parts.count < pose.size()) {
        auto part = [CALayer layer];
        part.minificationFilter = kCAFilterTrilinear;
        part.magnificationFilter = kCAFilterLinear;
        [self.layer addSublayer:part];
        [_parts addObject:part];
    }
    while (_parts.count > pose.size()) {
        [_parts.lastObject removeFromSuperlayer];
        [_parts removeLastObject];
    }
    _last.resize(pose.size());
    for (size_t i = 0; i < pose.size(); i++) {
        auto &draw = pose[i];
        auto &prior = _last[i];
        auto part = _parts[i];
        if (prior.texture != draw.sprite.image.get()) {
            prior.texture = draw.sprite.image.get();
            auto size = draw.sprite.rect.size;
            part.bounds = CGRectMake(0, 0, size.width, size.height);
            part.contents = (__bridge id) static_cast<CGImageRef>(scene.pixels(draw.sprite));
        }
        float opacity = draw.alpha;
        if (opacity != prior.opacity) {
            part.opacity = opacity;
            prior.opacity = opacity;
        }
        if (opacity < .001) continue;
        auto m = draw.matrix;
        auto p = m(draw.sprite.center());
        CGPoint anchor = CGPointMake(NSMidX(box) + (p.x - scene.width() * .5) * s,
                                     NSMidY(box) - (p.y - scene.height() * .5) * s);
        auto transform = CGAffineTransformMake(s * m.a, -s * m.b, -s * m.c, s * m.d, 0, 0);
        if (!CGAffineTransformEqualToTransform(prior.transform, transform)) {
            [part setAffineTransform:transform];
            prior.transform = transform;
        }
        if (!CGPointEqualToPoint(anchor, prior.point)) {
            part.position = anchor;
            prior.point = anchor;
        }
    }
    [CATransaction commit];
}
- (BOOL)tick:(double)elapsed cursor:(NSPoint)cursor {
    if (!_performance || !self.window.visible) return NO;
    auto p = [self convertPoint:[self.window convertPointFromScreen:cursor] fromView:nil];
    auto mouse = [self local:p];
    auto &settings = self.shelf->_desk.options;
    bool pass = settings.pass && !self.preview;
    bool quiet = settings.quiet;
    if (!self.preview && !_pressed) {
        BOOL ignore =
            pass || !NSPointInRect(p, self.bounds) || !_performance->contains(mouse, 2.2 / [self scale]);
        if (ignore != self.window.ignoresMouseEvents) self.window.ignoresMouseEvents = ignore;
    }
    if (quiet && _resting) return NO;
    _resting = quiet;
    if (pass) mouse = show::Command{}.mouse;
    if (self.preview && !NSPointInRect(p, self.bounds)) mouse = show::Command{}.mouse;
    bool lively =
        _performance->advance(elapsed, {mouse, 1. / [self scale], bool(_pressed), bool(_dragging), quiet});
    [self updatePose];
    return lively;
}
- (void)performAt:(show::Point)p {
    if (!_performance) return;
    auto &opts = self.shelf->_desk.options;
    _performance->tap(p, opts.quiet);
    _resting = NO;
    [self updatePose];
    [self.shelf wake];
}
- (void)cancelGrab {
    _pressed = NO;
    _dragging = NO;
}
- (void)rightMouseDown:(NSEvent *)event {
    if (self.preview) return;
    [self cancelGrab];
    self.shelf.focused = self.number;
    [NSMenu popUpContextMenu:[self.shelf menuFor:self.number] withEvent:event forView:self];
}
- (void)mouseDown:(NSEvent *)event {
    if (event.modifierFlags & NSEventModifierFlagControl) {
        [self rightMouseDown:event];
        return;
    }
    _pressed = YES;
    _dragging = NO;
    _anchor = [self convertPoint:event.locationInWindow fromView:nil];
    _start = [self.window convertPointToScreen:event.locationInWindow];
    _offset = self.window.frame.origin;
    if (!self.preview) {
        self.shelf.focused = self.number;
        [self.window orderFrontRegardless];
    }
    [self.shelf wake];
}
- (void)mouseDragged:(NSEvent *)event {
    if (!_pressed) return;
    auto cursor = [self.window convertPointToScreen:event.locationInWindow];
    double dx = cursor.x - _start.x, dy = cursor.y - _start.y;
    if (!_dragging && std::hypot(dx, dy) < 3.) return;
    _dragging = YES;
    if (!self.preview) [self.window setFrameOrigin:NSMakePoint(round(_offset.x + dx), round(_offset.y + dy))];
}
- (void)mouseUp:(NSEvent *)event {
    if (!_pressed) return;
    BOOL moved = _dragging;
    [self cancelGrab];
    if (moved) {
        if (!self.preview) [self.shelf drop:self];
    } else
        [self performAt:[self local:_anchor]];
    [self.shelf wake];
}
@end
