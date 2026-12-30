#pragma once
namespace show::stage {
inline void Pose::seats() const {
    auto strum = beat(.04, .36, 2.52, .67);
    auto lead = beat(.52, .51, 1.42, .83);
    double rhythm = strum * wave(2.17 * t);
    auto body = breathe(352, 392);
    auto head =
        body * turn({388, 127}, 1.54 * x + 4 * lead * wave(t * 1.09), .97 * x, -1.16 * b + rhythm * 1.4);
    auto stone = body * turn({643, 123}, 1.6 * x + 4.3 * strum * wave(t * 1.09 + .17), x, -1.25 * b);
    if (stand) put("shelf");
    put("body", body);
    put("front", head);
    put("right", stone);
    for (int i = 0; i < 5; i++)
        face(i,
             i == 2   ? head
             : i == 4 ? stone
                      : body,
             beat(.6 + i * .25, .22, .12, .24), lead * syllable(t - .21 * i));
    put("legs", body * joint(400, 279, 8.4 * lead * wave(1.07 * t)));
    put("pick", body * joint(211, 158, 8.6 * rhythm));
    put("sound", body * turn({421, 265}, 9 * lead, 0, -7.2 * lead));
    note(body, {257, 164}, .29, 32, -89, .39);
    note(head, {435, 97}, 1.11, 48, -94, .55);
    note(stone, {699, 123}, 1.92, 34, -80, .52);
    note(body, {243, 155}, 2.31, 34, -88, .42);
}
inline void Pose::school() const {
    double flash = beat(1.53, .073, .022, .315), smile = beat(.36, .38, .96, .67);
    double size = 1. + .023 * smile;
    auto frame = sizeAt(400, 204, size, size + .002 * b);
    put("body", frame);
    for (int i = 0; i < 5; i++) {
        double respond = beat(.13 + .105 * i, .19, .6, .58);
        face(i, frame, beat(1.63 + .023 * i, .082, .034, .168), respond * .7, .8, -8);
    }
    put("mic", frame * joint(140, 269, -16 * smile));
    put("shoe", frame * joint(226, 313, 7 * beat(.38, .28, 1.92, .62) * wave(t * 1.1)));
    put("sneaker", frame * joint(365, 308, 8 * beat(.1, .21, 1.3, .56) * wave(.96 * t + .31)));
    put("fret", frame * joint(666, 179, -3.2 * smile - 1.25 * b));
    for (int i = 0; i < 21; i++)
        put("led", frame * shift(38 + i * 35.8, 377), beat(.05 + .062 * i, .139, .34, .49));
    put("flash", frame, .48 * flash);
}
inline void Pose::graduation() const {
    double group = beat(.08, .89, 1.28, .93), song = beat(.11, .49, 1.31, .71);
    auto body = breathe(378, 395);
    put("body", body);
    auto left = body * turn({207, 117}, 3 * group + .86 * x, 2 * group, -.6 * b);
    auto right = body * turn({592, 100}, -4 * group + x * 1.37, -3.4 * group, -.83 * b);
    put("left", left);
    put("right", right);
    for (int i = 0; i < 5; i++) {
        double phase = .094 * std::abs(i - std::round((m.focus.x - 193) / 99));
        face(i,
             i == 0   ? left
             : i == 4 ? right
                      : body,
             beat(1.59 + phase, .101, .058, .148), song * .75 * syllable(t + .18 * i));
    }
    put("mic", body * turn({331, 195}, 9.3 * song, 0, -5 * song));
    for (int i = 0; i < 3; i++)
        sparkle(body, {154. + 221 * i, 55. - i * 4.}, 1.27 + .072 * i, .58);
}
inline void Pose::park() const {
    put("moon", sizeAt(399, 213, 1. + .005 * b, 1. + .005 * b));
    constexpr int order[] = {Masa, Monster, Ming, Stone, Ashin};
    constexpr double at[] = {183, 304, 404, 502, 613};
    int slot = 0;
    for (int i = 0; i < 5; i++) {
        if (!pick.contains(order[i])) continue;
        double dx = pick.count() == 5 ? 0. : 400 + (slot - (pick.count() - 1) * .5) * 124 - at[i];
        ++slot;
        double delay = .00084 * std::abs(m.focus.x - at[i] - dx);
        double thanks = beat(.35 + delay, .62, .36, .67);
        double hello = beat(1.61 + delay, .39, .85, .53);
        auto player =
            shift(dx, 0) *
            turn({at[i], 437}, (i < 2 ? 1.6 : -1.6) * thanks + .43 * x + .82 * hello * wave(t * .88)) *
            sizeAt(at[i], 440, 1., 1. + .003 * b - .019 * thanks);
        put("p" + std::to_string(i), player);
        face(i, player, thanks, hello * syllable(t + i * .1));
        if (i < 2)
            put("wave" + std::to_string(i),
                player *
                    joint(i ? 252 : 147, i ? 213 : 223, hello * 13 * wave(t * 1.62 - .22 * i) + 2 * thanks));
    }
}
inline void Pose::parkseat() const {
    double reach = beat(.07, .41, .16, .63), light = beat(.47, .16, 1.87, .83);
    double hi = beat(.62, .45, 1.69, .83), step = hi * wave(.99 * t);
    auto body = breathe(510, 410);
    put("body", body);
    for (int i = 0; i < 5; i++) {
        put("print" + std::to_string(i), body);
        face(i, body, beat(.43 + .18 * i, .18, .05, .19), hi * syllable(t + .13 * i));
    }
    put("paw", body * joint(320, 211, 12 * step));
    put("wave", body * joint(627, 310, 17 * hi * wave(1.58 * t) + 2 * x));
    put("foot", body * joint(718, 454, -8 * step));
    put("pair", body * joint(375, 456, 6 * hi * wave(.99 * t + .29)));
    put("point", body * turn({324, 357}, 4.5 * reach, 9 * reach, 2 * reach));
    put("switch", body, light * (.82 + .18 * wave(t * 2.11)));
    for (int i : {-1, 1}) {
        put("eye", body * shift(442 + i * 11.2 + hi * wave(.81 * t) * 2.2, 281), light);
        cue::beatRings(put, body, {442. + i * 33., 277}, i < 0 ? 180 : 0, t - .55, .57, .44);
    }
    for (int i = 0; i < 3; i++)
        sparkle(body, {371. + 27 * i, 115. + 21 * (i % 2)}, 1.27 + .22 * i, .47);
}
} // namespace show::stage
