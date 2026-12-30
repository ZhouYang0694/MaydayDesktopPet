#pragma once
namespace show::stage {
inline void Pose::stadium() const {
    double chorus = m.manual ? 0. : beat(2.03, .35, 1.09, .95);
    auto &game = m.love;
    double encore = envelope(game.finale, .28, .68, .82);
    double together = std::max(chorus, encore);
    double count = 0., swing = 0.;
    for (int i = 0; i < 4; i++) {
        double start = .22 + .452 * i;
        double bounce = m.manual ? 0. : beat(start, .163, .056, .281);
        double light = m.manual ? game.light[i] : std::max(game.light[i], beat(start, .11, .387, .228));
        if (i == 0)
            light = std::max(light, m.manual ? 1. - ease(game.timeout / .1) : 1 - beat(.51, .28, 3.18, .5));
        light = std::max(light, together);
        double s = 1. + .043 * bounce - .083 * game.down[i];
        auto key = shift(143 + 171.1 * i, 87 - 14 * bounce - 5 * together + 7 * game.down[i]) * stretch(s, s);
        put("ivory", key);
        put("gold", key, light);
        put(std::string(1, "LOVE"[i]), key);
        count += bounce;
        swing += bounce * (i % 2 ? 1 : -1);
        double since = game.finale - .085 * i;
        double rise = ease(since / 1.22), sz = .53 + .41 * rise;
        put("heart",
            shift(143. + 171.1 * i + 6 * wave(rise), 101. - 123. * rise) * spin(9 * wave(rise)) *
                stretch(sz, sz),
            envelope(since, .21, .46, .52));
    }
    constexpr int order[] = {Masa, Monster, Ashin, Stone, Ming};
    constexpr double at[] = {130, 261, 395, 517, 663};
    const char *parts[] = {"bass", "red", "vocal", "white", "drummer"};
    int slot = 0;
    for (int i = 0; i < 5; i++) {
        if (!pick.contains(order[i])) continue;
        double dx = pick.count() == 5 ? 0. : 400 + (slot - (pick.count() - 1) * .5) * 150. - at[i];
        ++slot;
        double cue = beat(.06 + i * .072, .29, 1.82, .57), phase = wave(t * 1.106 + .12 * i);
        double lift = together * (.5 - .5 * std::cos(6.2831853 * (2.22 * t + .065 * i)));
        auto person =
            shift(dx, 0) *
            turn({at[i], 367}, .34 * x + .88 * swing * cue + 1.95 * phase * together, 0, -10 * lift) *
            sizeAt(at[i], 382, 1., 1. + .003 * b + .018 * count);
        put(parts[i], person);
        face(i, person, .93 * lift, (cue + together) * syllable(t));
        if (i == 2) {
            put("point", person * joint(358, 213, -9 * cue + 7 * swing - 16 * together));
            put("mic", person * joint(422, 262, 4 * swing - 5 * together + 1 * grab));
        }
        if (i == 4) put("kick", person * joint(632, 328, 18 * count - 22 * lift));
    }
}
inline void Pose::express() const {
    // Distance, tyre angle and the lighting chase share the same timeline.
    // Both axles remain on one horizontal baseline.
    double left = ease(t / .62), right = ease((t - .54) / 2.65), park = ease((t - 3.1) / 1.29);
    double distance = -42 * left + 105 * right - 63 * park, ride = beat(.04, .56, 2.61, 1.11);
    auto base = shift(distance, 0);
    auto deck = base * shift(0, -.84 * b - .95 * ride * wave(2.03 * t));
    put("coach", deck);
    for (int i = 0; i < 3; i++) {
        double hub = i == 0 ? 144 : i == 1 ? 219 : 624;
        put("wheel" + std::to_string(i), base * joint(hub, 365, distance / 35. / rad(1.)));
    }
    for (int i = 0; i < 5; i++) {
        double hue = ride * (.5 + .5 * wave(1.23 * t - i * .22));
        put("window", deck * shift(81. + 124 * i, 240. + (i % 3) * 6), .76 * hue);
        put("window", deck * shift(142. + 124 * i, 257. - (i % 2) * 9), .66 * (ride - hue));
    }
    constexpr int order[] = {Stone, Masa, Ming, Ashin, Monster};
    constexpr double at[] = {128, 250, 388, 522, 642};
    const char *cast[] = {"white", "bass", "drums", "singer", "lead"};
    int slot = 0;
    for (int i = 0; i < 5; i++) {
        if (!pick.contains(order[i])) continue;
        double offset = pick.count() == 5 ? 0 : 390 + (slot - (pick.count() - 1) * .5) * 147. - at[i];
        ++slot;
        double bounce = ride * wave(1.43 * t + i * .23);
        auto person = deck * shift(offset, 0) * turn({at[i], 187}, 3.2 * bounce + .55 * b + .63 * x);
        put(cast[i], person);
        if (i == 2) put("stick", person * joint(416, 121, ride * 33 * wave(2.86 * t)));
        if (i == 3) {
            put("wand", person * joint(497, 91, -13 * ride + 7 * bounce));
            note(person, {564, 78}, 1.11, 41, -78, .48);
            note(person, {556, 82}, 1.55, 38, -78, .40);
        }
    }
    auto thread = deck * joint(713, 170, -8 * ride * wave(t * .64) + 1.35 * b + 1.8 * x);
    put("tether", thread);
    put("pink", thread * joint(729, 109, ride * 11 * wave(.84 * t) - 1.55 * b));
    put("rail", deck);
}
inline void Pose::roadster() const {
    double approach = beat(.18, 1.14, 1.11, 1.16), idle = beat(0, .3, .04, .64);
    double size = 1. + .06 * approach - .022 * idle;
    auto car = sizeAt(399, 608, size, size);
    double h = beat(.47, .39, 1.11, .61);
    auto players = car * sizeAt(400, 351, 1., 1. + .003 * b + .009 * h * wave(1.77 * t));
    put("band", players);
    auto solo = players * turn({390, 261}, -2.7 * h + 1.43 * x, 0, -3.5 * h - 1.28 * b + 2 * pressure);
    put("singer", solo);
    for (int i = 0; i < 5; i++)
        face(i, i == 2 ? solo : players, beat(.64 + i * .17, .12, .08, .18), h * syllable(t));
    put("mic", solo * joint(358, 208, -8 * h + h * wave(1.9 * t) * 4));
    put("cymbal", players * joint(329, 236, 7 * h * wave(3.25 * t)));
    put("windshield", car);
    auto lights = beat(.09, .11, .16, .17) + beat(.55, .13, .21, .21) + beat(2.26, .13, .07, .19);
    for (int i = 0; i < 2; i++)
        put("beam", car * shift(i ? 602. : 194., 453), lights);
    note(solo, {466, 118}, .89, 58, -76, .69);
    note(solo, {452, 117}, 1.43, 64, -56, .53);
}
inline void Pose::giant() const {
    double walk = beat(.02, .63, 2.38, 1.01), step = t * .95;
    double stride = walk * wave(.35 * t) * 28;
    auto hips = shift(stride, -(1.5 * b + walk * (2.9 + 2.2 * wave(2 * step))));
    put("tail", hips * joint(152, 344, -5.4 * walk * wave(step - .16) - .6 * b));
    for (int i = 0; i < 4; i++) {
        double gait = step + ((i == 0 || i == 3) ? .5 : 0.);
        double foot = std::max(0., wave(gait));
        double dx = walk * wave(gait - .25) * 6.8;
        double dy = -walk * foot * foot * 12.;
        constexpr double pivot[] = {172, 280, 383, 515};
        put("joint", hips * shift(pivot[i] + (i == 3 ? -13. : 0.), i == 1 ? 395. : 386.));
        put("foot" + std::to_string(i),
            shift(stride + dx, dy) * joint(pivot[i], 395, walk * wave(gait) * 6.5));
    }
    put("body", hips);
    constexpr int order[] = {Monster, Ashin, Stone};
    constexpr double at[] = {208, 310, 419};
    const char *cast[] = {"lead", "vocal", "gold"};
    int slot = 0;
    for (int i = 0; i < 3; i++) {
        if (!pick.contains(order[i])) continue;
        double offset = pick.count() >= 3 ? 0 : 316 + (slot - (pick.count() - 1) * .5) * 116 - at[i];
        ++slot;
        auto person =
            hips * shift(offset, 0) * joint(at[i], 165, .55 * b + 3.7 * walk * wave(step + i * .17));
        put(cast[i], person);
        face(i, person);
        if (i == 1) note(person, {345, 93}, 1.18, 53, -90, .53);
    }
    put("guard", hips);
    const Point rivets[] = {{145, 238}, {174, 196}, {225, 223}, {288, 213},
                            {325, 185}, {375, 187}, {418, 207}, {458, 196}};
    for (int i = 0; i < 8; i++)
        put("bulb", hips * shift(rivets[i]), walk * (.5 + .5 * wave(step * 1.48 - i * .15)));
    auto bow = beat(.64, .8, .28, .92);
    auto neck = hips * joint(443, 293, bow * 5.2 + walk * 1.8 * wave(step - .16) + .43 * b + .55 * y);
    put("neck", neck);
    put("head", neck * joint(684, 78, bow * 8.8 + y * 2.8 + walk * 1.6 * wave(step - .26)));
}
} // namespace show::stage
