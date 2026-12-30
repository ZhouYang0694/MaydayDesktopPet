#pragma once
namespace show {
namespace cue {
using namespace garden;
inline void pen(Ctx c, const char *s, double width, unsigned color, double opacity = 1.) {
    Mask m(s);
    stroke(c, color, width, opacity);
    CGContextAddPath(c, m.path.get());
    CGContextStrokePath(c);
}
inline Sprite note(unsigned color, unsigned border = 0xfff1ce) {
    return graphic(CGRectMake(-23, -31, 49, 62), 3, [=](Ctx c) {
        outline(
            c,
            "M-4 8 L-4 -23 Q-3 -28 1 -25 Q7 -19 17 -17 C22 -16 21 -2 16 -4 Q6 -5 4 -9 L4 14 C4 25 -14 31 -18 22 Q-23 11 -4 8 Z",
            color, 3.6, border);
    });
}
inline Sprite star(unsigned color = 0xffca43, unsigned margin = 0xfff4c6) {
    return graphic(CGRectMake(-27, -32, 54, 64), 3, [=](Ctx c) {
        outline(
            c,
            "M-1 -25 Q0 -30 2 -25 Q5 -6 20 -2 Q25 0 20 2 Q5 6 2 25 Q0 30 -2 25 Q-5 6 -20 2 Q-25 0 -20 -2 Q-5 -6 -1 -25 Z",
            color, 2.7, margin);
        oval(c, -.5, -.2, 3., 6.4, 0xfffbe1, .89);
    });
}
inline Sprite echo(unsigned color = 0xffd061, unsigned border = 0x672d18) {
    return graphic(CGRectMake(-5, -36, 54, 72), 3, [=](Ctx c) {
        auto lines = "M2 -14 Q18 0 2 14 M20 -29 Q50 -1 20 29";
        pen(c, lines, 12, border);
        pen(c, lines, 6.7, color);
    });
}
inline void ray(Ctx c, Point p, Point q, double width, unsigned ink, double a = 1.) {
    stroke(c, ink, width, a);
    CGContextMoveToPoint(c, p.x, p.y);
    CGContextAddLineToPoint(c, q.x, q.y);
    CGContextStrokePath(c);
}
inline Sprite glintStrings(Point a, Point b, int count, Point offset) {
    return graphic(CGRectMake(std::min(a.x, b.x) - 20, std::min(a.y, b.y) - 20, std::abs(a.x - b.x) + 40,
                              std::abs(a.y - b.y) + 40),
                   2, [=](Ctx c) {
                       for (int k = 0; k < count; k++) {
                           Point d = offset * (k - (count - 1) * .5);
                           ray(c, a + d, b + d, 4.4, 0xffdd84, .25);
                           ray(c, a + d, b + d, 1.48, 0xfff6d1, .95);
                       }
                   });
}
} // namespace cue
} // namespace show
