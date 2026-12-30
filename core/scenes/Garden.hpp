#pragma once
namespace show::stage {
inline void Pose::blue() const {
    double wind = beat(.05, .35, .62, 1.38), look = beat(.35, .4, .81, .61),
           release = beat(1.5, .41, .13, .68);
    double lean = dir() * (-3.8 * wind + 8. * release);
    Matrix pivot = turn({322, 718}, lean * .54, -dir() * 13 * wind, -4 * b - 7 * grab);
    double press = pressure * .026 + wind * .023 - .014 * grab;
    Matrix skin = pivot * sizeAt(322, 785, 1. + .62 * press, 1. - press + .004 * b);
    auto leaves = skin * turn({320, 261}, -x * 3.1 + lean + .85 * b - 5 * dir() * grab);
    put("west", leaves * joint(305, 238, -12 * wind + 7 * release));
    put("mid", leaves * joint(315, 239, -3 * wind + 8 * release));
    put("east", leaves * joint(340, 253, 12 * wind - 5 * release));
    put("shell", skin);
    auto face = pivot * turn({322, 514}, 4.7 * x + dir() * (12.4 * look - 5.9 * release),
                             12 * x + dir() * 14 * look, 9 * y + press * 270 - 12 * look);
    auto irises = face * shift(0, -12) * shift(4.4 * x + 3 * dir() * look, 5.3 * y - 2 * wind);
    put("left", face * shift(0, -12));
    put("right", face * shift(0, -12));
    put("irisL", irises);
    put("irisR", irises);
    double frown = beat(.17, .24, .85, .42);
    put("browL", face * turn({298, 440}, -5 * wind, 0, 6 * frown - 20 * release));
    put("browR", face * turn({339, 440}, 7 * wind, 0, 6 * frown - 13 * look));
    put("lip", face * turn({320, 573}, -dir() * 7 * look, 3 * x, 17 + 3 * frown - 4 * release));
    for (int i = 0; i < 2; i++)
        cue::beatRings(put, skin, {568, 303}, -24, t - 1.6 - .32 * i, .52, .95);
}
inline void Pose::rose() const {
    auto curl = beat(0, .48, .38, .48), bloom = beat(.75, .6, .78, .76);
    auto sway = dir() * (7.6 * bloom - 3 * curl);
    auto stem = breathe(747, 360);
    auto bloomM = stem * turn({356, 632}, sway + 2.2 * x + .6 * b, 2.6 * b, 13 * curl - 14 * bloom);
    put("stem", stem);
    put("body", bloomM);
    auto gaze = bloomM * shift(x * 6 + dir() * 4 * bloom, y * 7 - 6 * curl);
    put("irisL", gaze);
    put("irisR", gaze);
    put("mouth", bloomM * turn({372, 487}, x * 7, 3 * x, -10 * bloom));
    put("left", bloomM * joint(339, 614, 26 * curl - 14 * bloom - 2 * b));
    put("right", bloomM * joint(373, 623, -26 * curl + 12 * bloom + 2 * b));
    pop("heart", bloomM({616, 288}), 1.01, 1.13, -11);
    pop("heart", bloomM({653, 326}), 1.28, .77, 13);
}
inline void Pose::shrimp() const {
    double prep = beat(0, .22, .14, .3), swim = beat(.23, .38, .88, .86), stroke = swim * wave(1.49 * t);
    auto pose = breathe(564, 389) * turn({393, 386}, -8 * prep + 7 * swim + 2 * stroke, -37 * swim + 8 * prep,
                                         -41 * swim - 9 * stroke);
    put("joint", pose);
    put("tail", pose * joint(554, 201, 18 * prep + 13 * stroke - 2 * b + 8 * grab));
    put("body", pose);
    auto eye = pose * shift(5 * x - 5 * swim, 6 * y - 3 * stroke);
    put("irisL", eye);
    put("irisR", eye);
    put("mouth", pose * turn({217, 307}, 4 * stroke, 0, -3 * swim));
    for (int i = 0; i < 3; i++) {
        auto f = sat((t - .4 - i * .31) / 1.18);
        auto s = (.44 + .19 * i) * (.69 + .31 * ease(f / .21));
        put("bubble", shift(103 - 65 * f + 12 * wave(f + i * .33), 262 - 252 * f) * stretch(s, s),
            envelope(f, .2, .52, .28));
    }
}
} // namespace show::stage
