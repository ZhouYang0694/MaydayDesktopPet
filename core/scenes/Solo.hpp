#pragma once
namespace show::stage {
inline void Pose::apple() const {
    // The apple and the palm share the same contact point before launch
    // and at the catch. Only the fruit follows the free-flight parabola.
    auto dip = beat(.02, .26, .05, .25), toss = beat(.29, .25, .27, .41), catching = beat(.98, .19, .04, .29);
    auto offer = beat(1.39, .62, .65, .72);
    double flight = sat((t - .53) / .49);
    double arc = 4 * flight * (1 - flight);
    auto torso = turn({296, 496}, 1.6 * dip - 2.4 * offer + x * .65, 0, -2.1 * b + 4 * pressure - 4 * grab);
    auto head = torso * turn({294, 296}, 4.8 * arc - 5.4 * offer + 1.9 * x, 1.6 * x,
                             3 * dip - 4 * arc - 2 * offer + 1.6 * y);
    auto palm = torso * turn({214, 381}, -4 * dip + 6 * toss - 4 * catching - 6 * offer, -7 * offer,
                             6 * dip - 9 * toss + 6 * catching - 5 * offer);
    put("boots");
    put("jacket", torso);
    put("head", head);
    face(0, head, .77 * catching, offer * syllable(t), .3, 12);
    put("palm", palm);
    put("fruit", palm * turn({159, 280}, 12 * arc, -31 * arc, -71 * arc) *
                     sizeAt(157, 310, 1. + .13 * offer, 1. + .13 * offer));
    put("mic", torso * turn({342, 418}, 2.2 * offer + .91 * arc, 1.2 * offer, -1.6 * b - 4 * offer));
    sparkle(torso, {111, 172}, .58, .67);
    note(head, {346, 266}, 1.78, 95, -115, .62);
    note(head, {361, 249}, 2.24, 86, -81, .46);
}
inline void Pose::balloon() const {
    auto lift = beat(.15, .66, .99, .94);
    double offer = beat(.47, .43, 1.09, .77);
    auto coat = turn({206, 510}, 1.6 * lift + .85 * x, -1.6 * lift, -3 * b - 5 * grab + 3 * pressure);
    auto faceM = coat * turn({202, 267}, -5 * offer + x * 1.4, 0, 1.2 * y - 3 * offer);
    auto forearm = coat * turn({143, 281}, -4 * offer + 1.8 * offer * wave(t), -1 * offer, 2 * offer);
    auto knot = coat * joint(231, 353, 1.7 * lift + .6 * b - .8 * grab);
    auto tension = beat(.36, .79, 1.09, .95);
    auto cluster = knot * joint(296, 273, -3.4 * tension + 2.2 * lift * wave(.73 * t) + .56 * b);
    put("boots");
    put("float", cluster);
    put("bunch", cluster);
    put("ribbons", knot * joint(310, 324, -9 * lift * wave(.72 * t - .21) - 6 * grab - 1.1 * b));
    put("sleeve", forearm);
    put("coat", coat);
    put("head", faceM);
    face(0, faceM, beat(.7, .2, .2, .22), offer * syllable(t));
    put("bow", knot);
    auto mic = forearm * joint(68, 200, -9 * offer - 4 * lift * wave(.72 * t));
    put("mic", mic);
    note(mic, {54, 115}, .72, -46, -102, .73);
    note(mic, {63, 96}, 1.17, -28, -104, .55);
}
inline void Pose::racer() const {
    double lift = beat(.12, .41, 1.45, .72), reach = beat(.42, .38, .68, .79),
           waveHand = lift * wave(t * 1.52);
    auto body = turn({315, 492}, 1.15 * lift + .53 * x, -2 * lift, 3 * pressure - 3.6 * lift - 1.8 * b);
    auto arm = body * turn({390, 304}, -11 * lift + 5 * reach, 3 * lift, -3 * reach);
    auto hand = arm * joint(428, 281, 7 * waveHand + 13 * reach);
    auto head = body * turn({310, 269}, -4.8 * lift + 1.8 * x, 2 * x, 2 * y - 4 * lift);
    put("boots");
    put("torso", body);
    put("arm", arm);
    put("hand", hand);
    put("head", head);
    face(0, head, beat(1.66, .13, .04, .19), lift * syllable(t), .56, -12);
    auto call = body * joint(221, 383, 4.8 * reach + 2 * lift);
    put("call", call);
    note(hand, {459, 192}, .48, 57, -108, .67);
    note(hand, {486, 196}, 1.19, 60, -110, .52);
}
inline void Pose::pepsi() const {
    double riff = beat(.03, .31, 2.08, .65), high = beat(1.55, .54, .4, .69), stroke = riff * wave(t * 2.82);
    auto torso = turn({289, 480}, 1.4 * x - 2.8 * high + .98 * stroke, 3 * high, -2.4 * b + 3.1 * stroke);
    auto neck =
        torso * turn({291, 288}, 2 * x + 4 * riff * wave(1.41 * t) - 5.6 * high, 0, 2 * y + 3 * stroke);
    auto guitar = torso * joint(286, 437, -3.5 * high - 1.3 * stroke);
    auto hand = guitar * turn({195, 454}, 14 * stroke, -4 * stroke, 5 * stroke);
    put("denim");
    put("boots");
    put("jacket", torso);
    put("head", neck);
    face(0, neck, beat(1.57, .27, .47, .33), .7 * high);
    put("guitar", guitar);
    put("frets", guitar * shift(6 * stroke, -8 * stroke));
    put("pick", hand);
    for (int i = 0; i < 4; i++)
        note(guitar, {484., 264.}, .21 + .52 * i, 65, -92, .58 + .11 * (i % 2));
    sparkle(guitar, {465, 234}, 2.08, .62);
}
inline void Pose::thai() const {
    double close = beat(.02, .72, 1.77, .82), bow = beat(.59, .75, .55, .69);
    auto coat =
        turn({304, 447}, x * .54, 0, -2.2 * b + 6 * bow) * sizeAt(304, 455, 1 + .009 * bow, 1 - .058 * bow);
    auto faceM = coat * turn({303, 287}, 1.52 * x - 7.4 * bow, 1.4 * x, 1.8 * y + 15 * bow) *
                 sizeAt(306, 286, 1 + .02 * bow, 1 - .034 * bow);
    put("boots");
    put("shoulders", coat);
    put("coat", coat);
    put("sash", coat * joint(362, 438, 4.1 * bow * wave(.82 * t) + grab * 5 + 1.1 * b));
    put("right", coat * joint(382, 347, 26.2 * close));
    put("left", coat * joint(227, 346, -26.4 * close));
    put("head", faceM);
    face(0, faceM, beat(.68, .38, .84, .36), .37 * bow, 1., 11);
    sparkle(coat, {369, 433}, 1.58, .61);
}
inline void Pose::orbit() const {
    double travel = beat(0, .59, 2.35, 1.04), hi = beat(.19, .57, 1.82, .77);
    auto frame = turn({400, 450}, -2.3 * travel + 1.1 * x, 36 * travel * dir(), -17 * travel - 2 * b);
    auto head = frame * turn({391, 364}, 1.4 * x + 2.3 * hi, 1.7 * x, 2 * y - 2 * b - 3 * hi);
    auto arm = frame * joint(472, 393, 6 * hi * wave(t * 1.6) + 3 * hi);
    put("body", frame);
    put("leg", frame * joint(365, 531, 4.7 * travel * wave(t * .97)));
    put("arm", arm);
    put("hand", arm * joint(537, 288, hi * 12.3 * wave(t * 1.6 - .13)));
    put("head", head);
    face(0, head, beat(.99, .18, .16, .22), hi * syllable(t), 1., 7);
    auto globe =
        frame * joint(400, 391, 1.1 * travel * wave(.52 * t)) * joint(164, 251, travel * 8 * wave(.7 * t));
    put("planet", globe);
    auto medal = frame * joint(571, 162, 11 * travel * wave(.75 * t));
    put("crest", medal);
    sparkle(frame, {397, 49}, .24, .96);
    sparkle(medal, {569, 167}, 1.43, .63);
    sparkle(globe, {130, 213}, 2.91, .91);
}
} // namespace show::stage
