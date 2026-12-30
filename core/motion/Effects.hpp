#pragma once
namespace show {
namespace cue {
inline void sparkle(Player put, const char *key, Matrix host, Point p, double age, double scale = 1.,
                    double d = .48) {
    double q = sat(age / d), peak = std::sin(q * 3.141592653589793), s = (.04 + .96 * peak) * scale;
    put(key, host * shift(p) * spin(-29. + 73. * q) * stretch(s, s), peak);
}
inline void floatNote(Player put, Matrix host, Point start, double t, double vx, double vy, double size = 1.,
                      double d = .88, const char *key = "note") {
    double q = sat(t / d), bright = envelope(q, .21, .44, .35), s = size * (.44 + .56 * bright);
    put(key, host * shift(start + Point{q * vx + 9. * wave(q), vy * q}) * spin(23. - 37. * q) * stretch(s, s),
        bright);
}
inline void beatRings(Player put, Matrix host, Point at, double angle, double t, double duration,
                      double scale = 1.) {
    double f = sat(t / duration), v = envelope(f, .22, .35, .43), s = scale * (.75 + .38 * ease(f));
    put("echo", host * shift(at) * spin(angle) * shift(17. * f, 0.) * stretch(s, s), v);
}
inline double accent(double t, double at, double rate = .1) {
    return envelope(t - at, rate, .014, rate * 1.95);
}
inline Matrix lean(Point p, double turn, double dx = 0., double dy = 0.) {
    return shift(dx, dy) * about(p, spin(turn));
}
} // namespace cue
} // namespace show
