#pragma once
namespace show {
namespace photo {
using namespace cue;
inline void superpowers(Player put, const Acting &m, const std::vector<Face> &faces) {
    double p = m.react(m.hit);
    double t = m.action;
    auto body = sizeAt(310., 458., 1. - m.squeeze * .009, 1. + m.squeeze * .018 + .0042 * m.breath);
    put("base", body);
    for (int i = 0; i < 5; i++) {
        double a = m.react(i);
        auto look = m.gaze[i];
        double close = envelope(m.local(i) - .23, .09, .23, .19);
        double focus = m.hit == i ? 1. : .57;
        auto f = body *
                 lean(m.center[i], a * focus * (i % 2 ? 4.3 : -4.3), look.x * 1.57, look.y * 1.23 - 1.9 * a);
        faces[i].express(put, f, look, m.blink[i], close,
                         i == 3 ? 0. : a * focus * (.43 + .13 * wave(2.7 * t)), .44 * a);
    }
    auto power = [&](int i) { return m.react(i) * (m.hit == i ? 1. : .65); };
    auto first = power(0), second = power(1), third = power(2), fourth = power(3), last = power(4);
    auto mask = body * lean({70, 62}, -13.4 * first, -3.1 * first, -8.3 * first);
    put("mask", mask);
    auto glove = body * lean({190, 229}, 13.8 * second, -4.6 * second, -1.2 * second);
    put("gauntlet", glove);
    auto lens = body * joint(325, 190, 3.1 * third * wave(1.28 * t));
    put("belt", lens);
    put("wrap", body * shift(0., -2.2 * fourth));
    put("gear", body * joint(556, 44, 360. * ease(m.local(4) / 2.02)));
    put("hand", body * lean({587., 196.}, 7.1 * last, -.58 * last, -3. * last));
    put("warm", mask * shift(66, 71), .52 * first);
    put("warm", glove * shift(161, 212), .84 * second);
    auto circle = [&](int index, Matrix parent, Point origin, double scale) {
        double u = sat((m.local(index) - .138) / 1.64), f = envelope(u, .21, .54, .25),
               size = scale * (.63 + .41 * f);
        put("glyph", parent * shift(origin) * spin(186. * ease(u)) * stretch(size, size),
            f * (m.hit == index ? .98 : .53));
    };
    circle(1, glove, {160, 211}, .62);
    circle(2, lens, {325, 185}, .93);
    for (int i = 0; i < 2; i++) {
        double v = sat((m.local(3) - i * .91) / .83);
        put("shine", body * shift(393 + 78. * v, 131. + 4. * v) * spin(6.),
            fourth * envelope(v, .18, .66, .16));
    }
    double s = ease((m.local(4) - .073) / .72), out = ease((m.local(4) - 1.08) / .79);
    put("hundred",
        body * shift(533 + 22. * s, 384. - 144. * s - 41. * out) * spin(-22. + 37. * s - 26. * out),
        (m.hit == 4 ? last : 0.) * s * (1. - out));
    for (int i = 0; i < 5; i++) {
        Point effect[] = {{50, 63}, {139, 187}, {357, 188}, {448, 128}, {578, 59}};
        sparkle(put, "glint", body, effect[i], m.local(i) - .22, .48 + .21 * p, .81);
    }
}
} // namespace photo
inline void Rig::photo(const Acting &m, Player put) const {
    photo::superpowers(put, m, faces);
}
} // namespace show
