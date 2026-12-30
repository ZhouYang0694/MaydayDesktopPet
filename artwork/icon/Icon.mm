#import "Pink.hpp"
#include "../../macos/Drawing.hpp"

namespace pink {
static void gradient(CGContextRef c, unsigned a, unsigned b, CGPoint from, CGPoint to) {
    auto channel = [](unsigned k, int i) { return CGFloat((k >> i) & 255) / 255.; };
    CGFloat rgb[] = {channel(a, 16), channel(a, 8), channel(a, 0), 1.,
                     channel(b, 16), channel(b, 8), channel(b, 0), 1.};
    auto space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto grad = CGGradientCreateWithColorComponents(space, rgb, nullptr, 2);
    CGContextDrawLinearGradient(c, grad, from, to,
                                kCGGradientDrawsBeforeStartLocation | kCGGradientDrawsAfterEndLocation);
    CGGradientRelease(grad);
    CGColorSpaceRelease(space);
}
static void tile(CGContextRef c) {
    // Four identical continuous corners, with a long flat centre on each edge.
    CGContextBeginPath(c);
    CGContextMoveToPoint(c, 512, 100);
    CGAffineTransform step = CGAffineTransformMake(0, 1, -1, 0, 1024, 0);
    auto transform = CGAffineTransformIdentity;
    for (int i = 0; i < 4; i++) {
        auto a = [&](int x, int y) { return CGPointApplyAffineTransform(CGPointMake(x, y), transform); };
        auto b = a(666, 100);
        CGContextAddLineToPoint(c, b.x, b.y);
        auto curve = [&](CGPoint p, CGPoint q, CGPoint r) {
            CGContextAddCurveToPoint(c, p.x, p.y, q.x, q.y, r.x, r.y);
        };
        curve(a(759, 100), a(788, 104), a(829, 125));
        curve(a(861, 141), a(883, 163), a(899, 195));
        curve(a(920, 236), a(924, 265), a(924, 358));
        transform = CGAffineTransformConcat(transform, step);
    }
    CGContextClosePath(c);
}
static void icon(CGContextRef c, int pixels, bool windows, int nominal) {
    double unit = pixels / 1024.;
    CGContextTranslateCTM(c, 0, pixels);
    CGContextScaleCTM(c, unit, -unit);
    if (windows) {
        CGContextTranslateCTM(c, 512, 512);
        CGContextScaleCTM(c, 1.17, 1.17);
        CGContextTranslateCTM(c, -512, -512);
    }
    CGContextSaveGState(c);
    auto dark = CGColorCreateGenericRGB(.20, .075, .19, .17);
    CGContextSetShadowWithColor(c, CGSizeMake(0, -6. * unit), 12. * unit, dark);
    tile(c);
    paint(c, 0xf5e7df);
    CGContextFillPath(c);
    CGContextRestoreGState(c);
    CGColorRelease(dark);
    tile(c);
    CGContextClip(c);
    gradient(c, 0xfffaf3, 0xffeee5, {512, 130}, {512, 894});
    bool mini = nominal <= 40;
    CGContextSaveGState(c);
    auto soft = CGColorCreateGenericRGB(.51, .12, .19, .18);
    CGContextSetShadowWithColor(c, CGSizeMake(0, -21. * unit), 33. * unit, soft);
    paint(c, 0xb04e75, .75);
    ellipse(c, 512, 766, 316, 39);
    CGColorRelease(soft);
    CGContextRestoreGState(c);
    auto d = mini ? 648. : 617.;
    CGContextTranslateCTM(c, 512, 502);
    CGContextSaveGState(c);
    CGContextAddEllipseInRect(c, CGRectMake(-d / 2, -d / 2, d, d));
    CGContextClip(c);
    gradient(c, 0xff83b1, 0xf36099, {-94, -278}, {40, 309});
    CGContextRestoreGState(c);
    if (!mini) CGContextRotateCTM(c, -.093);
    if (mini) CGContextScaleCTM(c, 1.14, 1.14);
    CGContextTranslateCTM(c, -2, 0);
    for (int s : {-1, 1}) {
        paint(c, 0xffffff);
        ellipse(c, s * 57., -28., 109., 161.);
        paint(c, 0x319fe6);
        ellipse(c, s * 55. - 3., -26., 61., 115.);
    }
    CGContextSetRGBStrokeColor(c, .10, .048, .088, 1.);
    mouth(c, mini ? 37 : 28);
}
} // namespace pink
int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc != 2) return 2;
        std::filesystem::path root(argv[1]);
        auto mac = root / "Mayday.iconset";
        std::filesystem::create_directories(mac);
        auto emit = [&](int px, const std::filesystem::path &path, bool win) {
            int n = px < 384 ? px * 4 : px;
            auto v = cocoa::canvas(n, n);
            pink::icon(v.get(), n, win, px);
            if (n == px) {
                cocoa::save(v.get(), path);
                return;
            }
            auto c = cocoa::canvas(px, px);
            auto img = CGBitmapContextCreateImage(v.get());
            CGContextDrawImage(c.get(), CGRectMake(0, 0, px, px), img);
            CGImageRelease(img);
            cocoa::save(c.get(), path);
        };
        for (int pt : {16, 32, 128, 256, 512})
            for (int mult : {1, 2}) {
                auto s = std::to_string(pt);
                emit(pt * mult, mac / ("icon_" + s + "x" + s + (mult == 2 ? "@2x" : "") + ".png"), false);
            }
        for (int px : {16, 24, 32, 48, 64, 128, 256})
            emit(px, root / (std::to_string(px) + ".png"), true);
    }
}
