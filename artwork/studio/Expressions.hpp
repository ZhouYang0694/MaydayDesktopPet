#pragma once
namespace show {
inline Sprite blush(Point p, double w, double h, unsigned tint, double opacity) {
    return graphic(CGRectMake(p.x - w, p.y - h, w * 2, h * 2), 2, [=](Ctx c) {
        CGContextTranslateCTM(c, p.x, p.y);
        CGContextScaleCTM(c, w, h);
        double r = (tint >> 16 & 255) / 255., g = (tint >> 8 & 255) / 255., b = (tint & 255) / 255.;
        CGFloat stops[] = {0., .48, 1.}, v[] = {r, g, b, opacity, r, g, b, .63 * opacity, r, g, b, 0.};
        auto grad = CGGradientCreateWithColorComponents(colors(), v, stops, 3);
        CGContextDrawRadialGradient(c, grad, CGPointZero, 0., CGPointZero, 1., 0);
        CGGradientRelease(grad);
    });
}
inline Sprite eyelid(Point p, double w, unsigned color, double thickness) {
    return graphic(CGRectMake(p.x - w * .82, p.y - w * .55, w * 1.64, w * 1.1), 3, [=](Ctx c) {
        stroke(c, color, thickness);
        CGContextMoveToPoint(c, p.x - .405 * w, p.y + .091 * w);
        CGContextAddCurveToPoint(c, p.x - w * .225, p.y - .166 * w, p.x + w * .218, p.y - .166 * w,
                                 p.x + w * .405, p.y + .091 * w);
        CGContextStrokePath(c);
    });
}
inline Sprite song(Point p, double width, double height, unsigned ink, bool teeth, bool clay) {
    return graphic(CGRectMake(p.x - width * .73, p.y - height * .39, width * 1.46, height * 1.8), 3,
                   [=](Ctx c) {
                       CGContextTranslateCTM(c, p.x, p.y);
                       CGContextScaleCTM(c, width, height);
                       auto path = [c]() {
                           CGContextMoveToPoint(c, -.46, -.015);
                           CGContextAddCurveToPoint(c, -.21, .051, .21, .051, .46, -.015);
                           CGContextAddCurveToPoint(c, .552, .029, .435, .93, 0, .935);
                           CGContextAddCurveToPoint(c, -.435, .93, -.552, .029, -.46, -.015);
                           CGContextClosePath(c);
                       };
                       if (clay) {
                           CGContextSaveGState(c);
                           CGContextTranslateCTM(c, 0, .069);
                           path();
                           stroke(c, 0xffedcd, .115, .71);
                           CGContextStrokePath(c);
                           CGContextRestoreGState(c);
                       }
                       CGContextSaveGState(c);
                       path();
                       CGContextClip(c);
                       fill(c, clay ? 0x481719 : 0x652426);
                       CGContextFillRect(c, CGRectMake(-1, -.4, 2, 2));
                       oval(c, 0., .989, .48, .56, clay ? 0xe26d67 : 0xff8981);
                       oval(c, -.09, .62, .25, .104, 0xffb09a, .46);
                       if (teeth) {
                           oval(c, 0., -.065, .588, .277, 0xfff8ee);
                       }
                       CGContextRestoreGState(c);
                       stroke(c, ink, clay ? .078 : .104);
                       path();
                       CGContextStrokePath(c);
                   });
}
} // namespace show
