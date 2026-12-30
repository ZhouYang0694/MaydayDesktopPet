#pragma once
namespace show::stage {
inline void Pose::threeguitar() const {
    double verse = beat(.02, .43, 1.93, .63), pickUp = beat(.25, .33, 2.2, .53);
    double hit = beat(1.24, .34, .48, .72), crowd = beat(.83, .46, .78, .64);
    double eighth = pickUp * wave(2.08 * t - .12);
    auto base = breathe(511, 403);
    auto lead = base * turn({242, 151}, .89 * x + 5 * verse + 2.7 * eighth, -2 * verse, -1.45 * b);
    auto guitar = base * turn({393, 145}, 2.86 * pickUp * wave(t * 1.04), .68 * x, -.84 * b + 2 * eighth);
    put("body", base);
    put("lead", lead);
    put("hair", guitar);
    face(0, lead, beat(1.09, .175, .4, .2), verse * syllable(t));
    face(1, guitar, hit, .53 * hit, .96, -8);
    face(2, base, beat(.61, .18, .08, .17), .55 * hit);
    put("open", base * joint(255, 270, 11.1 * crowd));
    put("song", base * turn({183, 205}, 4.5 * verse, 1. * verse, -5 * verse));
    put("strum", base * joint(324, 238, 10.2 * eighth));
    put("fist", base * turn({560, 200}, -14.7 * hit + 2.7 * eighth, 0, -4.4 * hit));
    note(lead, {159, 137}, .42, -32, -81, .59);
    note(base, {288, 294}, 1.17, -42, -71, .54);
    note(base, {678, 181}, 2.1, 37, -81, .72);
    sparkle(base, {639, 92}, 1.32, .68);
}
inline void Pose::horizon() const {
    double fall = beat(.12, 1.4, 1.25, 1.32), song = beat(.74, .44, 1.98, .66),
           groove = beat(.09, .37, 2.75, .56);
    double rhythm = wave((t - .48) * 1.6) * groove;
    auto band = breathe(504, 400);
    put("body", band);
    put("dusk", band * shift(103 * wave(.196 * t) * fall, 54 * fall), .97 * fall);
    auto bpm = [&](double when) { return beat(when, .12, .021, .31); };
    double crash = bpm(.41) + bpm(1.66) + bpm(2.91), hat = bpm(1.046) + bpm(2.296);
    put("crash", band * joint(320, 332, 10.8 * crash * wave(4.9 * t)));
    put("hat", band * joint(460, 357, 7.4 * hat * wave(5.36 * t)));
    put("stick", band * joint(378, 360, 10 * rhythm - 38 * crash));
    put("sing", band * turn({576, 376}, song * 6, 1.4 * song, -2 * song));
    for (int i = 1; i < 5; i++)
        face(i, band, beat(.93 + i * .37, .18, .093, .21), .6 * song * syllable(t + i * .18));
    for (int i = 0; i < 3; i++) {
        Point wrists[] = {{66, 402}, {182, 396}, {668, 401}};
        put("hand" + std::to_string(i),
            band * about(wrists[i], spin(15.3 * groove * wave(1.6 * t + .17 * i))));
    }
    for (int i = 0; i < 5; i++) {
        bool right = i % 2;
        cue::beatRings(put, band, right ? Point{459, 351} : Point{315, 324}, -89, t - .49 - .625 * i, .42,
                       .36);
        sparkle(band, {167. + i * 113, 133. + 36 * wave(i * .71)}, .97 + .37 * i, .43);
    }
}
// Resolve the two endpoints exactly. Runners use pairs of palms. Singers use
// a shoulder and a wrist. The same contact positions drive both neighbours.
inline Matrix connect(Point from, Point to, Point a, Point z) {
    auto v = to - from, w = z - a;
    double length2 = sq(v.x) + sq(v.y);
    double c = (v.x * w.x + v.y * w.y) / length2, s = (v.x * w.y - v.y * w.x) / length2;
    return shift(a) * Matrix{c, s, -s, c, 0, 0} * shift(-from.x, -from.y);
}
inline void Pose::handrose() const {
    double lift = beat(.12, .76, 1.64, .92), line = beat(.03, .39, 1.22, .65);
    double listen = beat(1.41, .61, .66, .81);
    double sway = lift * wave(t * .66 + .27);
    auto body = breathe(755, 366);
    auto left = body * turn({229, 361}, -1.23 * x - 4.9 * listen + 1.6 * sway, 3 * line, -1.41 * b);
    auto right = body * turn({512, 334}, .9 * x - 4.8 * line - 1.46 * sway, -3.6 * listen, -1.8 * b);
    auto grip = turn({364, 520}, 3 * sway, 6.3 * sway, -26 * lift + 4.5 * sway);
    Point l = {289, 417}, r = {420, 451}, a = {347, 510}, z = {390, 508};
    put("body", body);
    put("left", body * connect(l, a, l, grip(a)));
    put("right", body * connect(r, z, r, grip(z)));
    put("joined", body * grip);
    put("girl", left);
    put("singer", right);
    face(0, left, beat(.53, .2, .17, .21), listen * syllable(t - .14), .78, 5);
    face(1, right, beat(2.1, .17, .29, .24), line * syllable(t), .76, -4);
    put("loose", body * joint(175, 428, 4.3 * lift + 1.86 * sway));
    put("mic", body * turn({454, 432}, -6 * line + 7 * listen, -4 * listen, -7 * line));
    note(right, {404, 304}, .17, -36, -83, .61);
    note(left, {332, 320}, 1.63, 25, -112, .6);
    note(right, {398, 300}, 2.35, -30, -89, .46);
}
inline void Pose::family() const {
    double hug = beat(.08, .66, 1.64, 1.1), sway = hug * wave(.41 * t - .08);
    double breatheIn = beat(.22, .32, .39, .49), eyes = beat(.51, .17, .93, .33);
    auto body = breathe(769, 350) * joint(350, 766, sway * 2.76);
    auto heads = body * turn({368, 330}, 1.65 * sway - .84 * hug, .91 * x - 3 * hug, -2 * b + 6.5 * hug);
    put("body", body);
    put("heads", heads);
    face(0, heads, eyes, .54 * breatheIn, .75, -18);
    face(1, heads, eyes, .67 * hug * syllable(t), .71, -5);
    put("reply", body * turn({474, 468}, -7.6 * hug, -3 * hug, -3.6 * breatheIn));
    put("forearm", body * turn({488, 391}, 1.66 * hug, 2.5 * hug, -1.2 * b));
    note(body, {148, 376}, .02, -43, -70, .59);
    pop("heart", body({278, 85}), .81, .85, -8);
    pop("heart", body({347, 65}), 1.43, .48, 9);
    note(body, {559, 434}, 2.23, 41, -92, .62);
}
inline void Pose::circle() const {
    constexpr Point palm[] = {{301, 151}, {494, 146}, {651, 214}, {688, 360},
                              {510, 450}, {301, 448}, {124, 365}, {148, 224}};
    constexpr Point ankle[] = {{353, 204}, {567, 222}, {730, 409}, {638, 511},
                               {365, 536}, {156, 504}, {66, 382},  {201, 237}};
    const double go = beat(.04, .44, 3.21, .69);
    const double theta = .125 * go * wave(.354 * t - .114);
    double co = std::cos(theta), si = std::sin(theta);
    Point linked[8];
    for (int i = 0; i < 8; i++) {
        Point r = palm[i] - Point{406, 294};
        // Project the ring on the stage floor. Each independent footfall
        // has half the displacement of a clasp shared by two dancers.
        linked[i] = {406 + r.x * co - r.y * si * 1.64,
                     294 + r.y * co + r.x * si / 1.64 - 3.4 * go * (1 + wave(t * 1.72 - i * .117))};
    }
    for (int i = 0; i < 12; i++) {
        double alpha = beat(.047 + i * .126, .27, 1.54, .92), phase = i / 12. + theta * .16;
        put("lamp", shift(401 + 104 * wave(phase), 292 - 48 * wave(.25 + phase)) * stretch(.62, .62), alpha);
    }
    for (int i : {0, 1, 7, 2, 6, 3, 5, 4}) {
        int j = (i + 1) % 8;
        auto person = breathe(563, 400) * connect(palm[i], palm[j], linked[i], linked[j]);
        double step = go * wave(t * 1.72 - i * .117 + .15);
        put("fan" + std::to_string(i), person);
        put("step" + std::to_string(i), person * about(ankle[i], spin((i % 2 ? -1. : 1.) * 9.2 * step)));
    }
    note({}, linked[7], .53, -30, -82, .41);
    note({}, linked[2], 1.37, 40, -65, .45);
    note({}, linked[1], 2.29, 44, -94, .42);
    note({}, linked[6], 3.27, -44, -83, .41);
}
} // namespace show::stage
