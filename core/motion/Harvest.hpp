#pragma once
namespace show {
namespace garden {
inline double angle(Point p) {
    return std::atan2(p.y, p.x) / rad(1.);
}
// All joints and weight shifts are functions of elapsed time. The orange and
// the rabbit never have independent timelines that could drift out of sync.
struct Pull {
    double t, bend, struggle, rise, replace, aloft, plant, look, carry;
    Matrix torso, head, ears, pom, root, leaves, hand, sleeve, bottom;
    explicit Pull(const Acting &m) {
        t = m.action;
        bend = envelope(t - .016, .315, .06, .436);
        struggle = envelope(t - .336, .382, .023, .347);
        rise = ease((t - .725) / .524);
        replace = ease((t - 2.045) / .716);
        aloft = rise * (1. - replace);
        plant = envelope(t - 2.285, .467, .048, .421);
        look = envelope(t - 1.224, .356, .307, .415);
        double tilt = envelope(t - .725, .443, .014, .515);
        double offer = envelope(t - 1.288, .41, .329, .505);
        double heave = envelope(t - .54, .49, .22, .66);
        carry = 143.5 * aloft + 4.6 * struggle + 2.3 * tilt;
        double bodyShift = -10.5 * bend + 10. * aloft + 3.3 * heave - 6.7 * plant;
        double bodyY =
            12.6 * bend - 10.8 * aloft - 6.2 * heave + 11. * plant - 1.85 * m.breath - 4.2 * m.squeeze;
        torso = shift(bodyShift * .51, bodyY * .57) *
                joint(352, 408, -4.27 * bend + 4.5 * aloft - 2.8 * plant) *
                sizeAt(350, 410, 1. + .024 * bend + .018 * plant,
                       1. - .087 * bend + .087 * aloft - .066 * plant + .028 * m.squeeze);
        double headX = bodyShift + 17.4 * aloft + 2. * look + .58 * m.gaze[0].x;
        double headY = bodyY + 7.2 * bend - 31. * aloft + 5.95 * plant - 3.17 * struggle - 9. * look;
        head = shift(headX, headY) * joint(334, 225,
                                           -6.2 * bend + 1.5 * struggle + 3.4 * heave + 1.2 * aloft -
                                               4. * look - 3.8 * plant + .43 * m.gaze[0].x);
        double earWave = -3.44 * bend + 2.9 * struggle - 4.8 * tilt + 2.14 * offer + 3.32 * plant;
        ears = head * about({335, 155}, Matrix{1., 0., -std::tan(rad(earWave + .22 * m.breath)), 1., 0., 0.});
        pom = shift(.19 * bodyShift, .61 * bodyY + 2.13 * m.breath) *
              joint(415, 432, 9.6 * bend - 11. * aloft + 7. * plant);
        double twist = -1.38 * bend + 1.25 * struggle - 6.9 * tilt - 3.2 * offer;
        root = shift(-3.66 * bend - 18.8 * aloft, -carry) * joint(125, 456, twist);
        bottom = root * sizeAt(125, 463, 1., .762 + .238 * ease((carry - 1.) / 36.));
        leaves =
            root *
            joint(159, 371,
                  -6.2 * bend + 4.2 * struggle - 2.7 * tilt - 3.3 * offer - 5.9 * plant - .65 * m.breath) *
            sizeAt(159, 367, 1., 1. - .064 * bend + .083 * struggle - .04 * plant);
        // Solve the wrist from a fixed point on the front leaf. The fingers
        // follow the leaf first. The sleeve bridges the wrist to the shoulder.
        Point grip = {220, 344}, pivot = leaves(grip);
        Point shoulder = {358, 330}, target = torso(shoulder);
        auto theta = angle(target - pivot) - angle(shoulder - grip);
        hand = shift(pivot) * spin(theta * .84) * shift(-grip.x, -grip.y);
        // Constrain both cuff tips to the paw and the third vertex to the shoulder.
        Point cuff = {273, 304}, other = {289, 390};
        Point gap = target - hand(shoulder);
        double lever =
            (shoulder.x - cuff.x) - (shoulder.y - cuff.y) * (other.x - cuff.x) / (other.y - cuff.y);
        double sx = 1. / lever, sy = -(other.x - cuff.x) / (other.y - cuff.y) / lever;
        Matrix f = hand;
        f.a += gap.x * sx;
        f.c += gap.x * sy;
        f.b += gap.y * sx;
        f.d += gap.y * sy;
        f.tx -= gap.x * (sx * cuff.x + sy * cuff.y);
        f.ty -= gap.y * (sx * cuff.x + sy * cuff.y);
        sleeve = f;
    }
};
inline void crumbs(const Pull &a, Player put) {
    // Small clods follow ballistic arcs and vanish into the soil on contact.
    auto dirt = [&](const char *name, double start, double duration, double x, double dx, double height,
                    double scale) {
        double t = sat((a.t - start) / duration);
        double h = 4. * height * t * (1. - t);
        put(name, shift(x + t * dx, 518. - h) * spin(dx * t * 4.35) * stretch(scale, scale), ease(h / 12.));
    };
    dirt("dirtA", .886, .588, 62., -35., 62., .89);
    dirt("dirtB", .919, .481, 83., -19., 36., .94);
    dirt("dirtA", .875, .566, 182., 26., 49., .82);
    dirt("dirtB", .954, .474, 151., 14., 34., 1.);
    dirt("dirtB", 2.61, .25, 44., -17., 22., .81);
    dirt("dirtB", 2.619, .275, 194., 12., 24., .94);
}
} // namespace garden
inline void Rig::bun(const Acting &m, Player put) const {
    using namespace garden;
    Pull g(m);
    double pull = m.react(0), take = m.react(1);
    auto a = m.gaze[0], b = m.gaze[1];
    put("tail", g.pom);
    put("boots");
    put("rabbitHead", g.head);
    put("ears", g.ears);
    auto rabbit = g.head *
                  shift(4.15 * a.x * (1. - pull) - 4.25 * pull - 3.3 * g.look,
                        3.15 * a.y * (1. - pull) + 2.6 * pull + 2.55 * g.bend - 1.22 * g.look) *
                  joint(316., 218., m.roll[0]);
    put("rEyes", rabbit);
    put("rEyes2", rabbit);
    put("rCheekL", rabbit);
    put("rCheekR", rabbit);
    put("rNose", rabbit);
    put("rLip", rabbit * shift(0, -1.55 * pull));
    put("shirt", g.torso);
    put("hollow");
    put("groundShade", sizeAt(125, 517, 1. - .21 * g.aloft, 1.), 1. - .67 * g.aloft);
    put("leaves", g.leaves);
    put("roundBase", g.bottom);
    put("orange", g.root);
    auto carrot = g.root *
                  shift(3.8 * b.x * (1. - take) + 4.5 * take + 2.63 * g.look,
                        2.9 * b.y * (1. - take) - 4. * take - 2.2 * g.look) *
                  joint(129., 437., m.roll[1]);
    put("vEyes", carrot);
    put("vLip", carrot * shift(0, 1.65 * take));
    put("sleeve", g.sleeve);
    put("paw", g.hand);
    crumbs(g, put);
    put("soil");
}
} // namespace show
