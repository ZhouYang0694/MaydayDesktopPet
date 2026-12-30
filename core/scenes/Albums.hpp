#pragma once
namespace show::stage {
inline void Pose::backroom() const {
    double wake = beat(.34, .28, 2.65, .81), click = beat(.04, .26, .08, .25);
    double beatIn = beat(.62, .38, 1.94, .77);
    double rhythm = wave(1.74 * t) * beatIn;
    auto room = breathe(502, 391);
    put("body", room);
    put("disc", room * sizeAt(743, 248, .76, 1.) * joint(743, 248, 720 * ease((t - .39) / 3.36)) *
                    sizeAt(743, 248, 1. / .76, 1.));
    put("screen", room, wake);
    for (int i = 0; i < 8; i++) {
        double amp = .48 + .33 * wave(t * (1.6 + i * .018) + .09 * i) + .16 * wave(3.51 * t - .16 * i);
        put("bar", room * shift(91 + 5.05 * i, 293 - .91 * i) * spin(-8) * stretch(1., .27 + 1.24 * amp),
            wake);
    }
    auto head =
        room * turn({409, 248}, -3.3 * rhythm - 2.3 * wake + .9 * x, -2.1 * wake, -1.35 * b + 2.1 * rhythm);
    put("head", head);
    put("shoe", room * joint(372, 421, 10 * rhythm));
    put("rest", room * turn({186, 354}, 14 * click, -3.1 * click, 1.2 * click));
    put("drum", room * joint(307, 242, 30 * rhythm));
    for (int i = 0; i < 5; i++)
        face(i, i == 2 ? head : room, beat(.47 + .23 * i, .16, .1, .23),
             beatIn * (i == 2 ? 1. : .49) * syllable(t + .05 * i));
    note(room, {129, 255}, .42, 34, -81, .48);
    note(room, {151, 284}, 1.06, 32, -63, .39);
    note(head, {437, 220}, 1.83, 36, -62, .42);
    sparkle(room, {525, 94}, 2.54, .48);
}
inline void Pose::first() const {
    constexpr Point numbers[] = {{94, 82},  {168, 83}, {255, 116}, {428, 72},
                                 {604, 55}, {680, 55}, {688, 142}};
    auto base = breathe(515, 404);
    double start = beat(.16, .48, 1.51, .82);
    auto head = base * turn({250, 363}, 6.5 * start + .57 * x, 3.1 * start, -1.42 * b - 2 * start);
    put("body", base);
    put("head", head);
    for (int i = 0; i < 7; i++) {
        double delay = .23 * (m.focus.x < 400 ? i : 6 - i);
        double phase = ease((t - delay) / .69);
        // Turn each number on its horizontal axle and settle it back upright.
        put("n" + std::to_string(i),
            base * about(numbers[i], stretch(1., .03 + .97 * std::abs(std::cos(phase * rad(180))))));
    }
    put("foot", base * joint(376, 463, 6 * start * wave(1.25 * t)));
    put("hand", base * joint(497, 309, 7.8 * start * wave(1.25 * t - .11)));
    for (int i = 0; i < 5; i++) {
        double follow = beat(.22 + .34 * i, .17, .12, .36);
        face(i, i == 1 ? head : base, follow * .97, follow * .63, 1.2);
    }
    sparkle(base, {144, 64}, 1.68, .44);
    sparkle(base, {631, 110}, 2.46, .52);
}
inline void Pose::loves() const {
    int first = std::clamp(int(m.focus.x / 160.), 0, 4);
    auto root = breathe(300, 402);
    put("body", root);
    for (int i = 0; i < 5; i++) {
        double cue = .04 + std::abs(first - i) * .185;
        double hello = beat(cue, .33, .16, .43), smile = beat(1.68, .32, .52, .63);
        auto head = root * shift(0, -14 * hello - 1.3 * b - .92 * y);
        put("tile" + std::to_string(i), head);
        face(i, head, smile, .88 * hello + .65 * smile);
    }
    pop("heart", {99. + 153 * first, 64}, 1.83, .74);
}
inline void Pose::rewind() const {
    constexpr int order[] = {Masa, Monster, Ming, Stone, Ashin};
    constexpr double center[] = {109, 254, 387, 527, 682}, px[] = {68, 293, 437, 0, 732},
                     py[] = {116, 121, 123, 0, 116};
    int k = 0;
    for (int i = 0; i < 5; i++) {
        if (!pick.contains(order[i])) continue;
        auto suffix = std::to_string(i);
        double rest = pick.count() == 5 ? center[i] : 400 + (k - (pick.count() - 1) * .5) * 147;
        ++k;
        double delay = .05 + std::abs(rest - m.focus.x) * .00108;
        double salute = beat(delay, .34, 1.62, .63), nod = beat(delay + .3, .46, .3, .69);
        double tempo = salute * wave(t * (1.41 + .054 * i) - delay);
        auto body = shift(rest - center[i], 0) * breathe(347, center[i]) *
                    joint(center[i], 344, .37 * x + 1.05 * tempo);
        auto head = i == 3 ? body * turn({527, 125}, -7.9 * nod, 0, 4.1 * nod) : body;
        put("p" + suffix, body);
        if (i == 3)
            put("bow", head);
        else
            put("hi" + suffix, body * joint(px[i], py[i], (i == 0 ? -1. : 1.) * 10.1 * tempo));
        if (i == 4) put("mic", body * joint(632, 180, 8.2 * salute * wave(1.03 * t)));
        face(i, head, i == 3 ? nod : beat(.72 + delay, .12, .079, .16), .69 * salute * syllable(t - delay),
             .85, -8);
    }
}
inline void Pose::poem() const {
    double wind = beat(.09, .53, 1.45, 1.28), turnHead = beat(.41, .81, .57, .89);
    auto bench = breathe(458, 390);
    put("body", bench);
    put("twig", bench * joint(217, 53, 6.4 * wind * wave(t * .86)));
    put("tip", bench * joint(678, 61, 7.6 * wind * wave(t * .86 - .22)));
    put("cross", bench * joint(86, 367, 7 * wind * wave(t * 1.16)));
    put("toe", bench * joint(194, 395, 7 * wind * wave(t * 1.16 - .31)));
    auto head = bench * turn({384, 248}, -4.11 * turnHead + .67 * x, 1.23 * x, -1.2 * b - 1.9 * turnHead);
    put("head", head);
    for (int i = 0; i < 5; i++)
        face(i, i == 2 ? head : bench, beat(.55 + i * .41, .1, .06, .165), turnHead * .42);
    for (int i = 0; i < 2; i++) {
        double u = sat((t - .33 - .5 * i) / 2.87);
        double px = (i ? 702. : 152.) + (i ? -1 : 1) * (139 * u + 33 * wave(1.73 * u));
        double py = (i ? 71. : 76.) + u * (i ? 274 : 320) - 8 * wave(3 * u);
        auto leaf = shift(px, py) * spin(40 * wave(2.18 * u) + 67 * u) *
                    stretch(.3 + .7 * std::abs(wave(1.84 * u + .19)), .94);
        put("leaf", bench * leaf, envelope(u, .13, .68, .19));
    }
}
inline void Pose::autobio() const {
    double right = dir(), wind = beat(.09, .86, 1.54, 1.35);
    double gust = wind * (.72 + .28 * wave(.85 * t)) * right;
    constexpr double at[] = {112, 256, 401, 546, 693};
    for (int i = 0; i < 5; i++) {
        auto k = std::to_string(i);
        double wait = .168 * (right > 0 ? i : 4 - i);
        double lean = beat(.19 + wait, .57, .87, 1.19);
        auto body = breathe(301, at[i]) * joint(at[i], 295, 1.41 * lean * right);
        auto head = body * turn({at[i], 143}, 1. * x - 4.33 * lean * right, 1.24 * x, -.82 * b);
        put("p" + k, body);
        put("head" + k, head);
        face(i, head, beat(.89 + wait, .15, .44, .35), .54 * lean, .81, -7);
    }
    Matrix breeze = {1., 0., -.32 * gust, 1., .32 * gust * 323., 0.};
    put("wheat", breeze);
    for (int i = 0; i < 9; i++) {
        double u = sat((t - .33 - .21 * i) / 1.76);
        double px = (right > 0 ? 71. : 153.) + (i * 97) % 568 + right * 132 * u,
               py = 298. - (38. + i % 3 * 36.) * wave(.5 * u) - 27 * u;
        put("grain", shift(px, py) * spin(230 * u + 13 * i), envelope(u, .15, .49, .36));
    }
}
} // namespace show::stage
