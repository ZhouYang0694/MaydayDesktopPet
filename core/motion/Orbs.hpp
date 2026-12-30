#pragma once
namespace show {
inline void Rig::ball(const Acting &m, Player put) const {
    const auto gaze = m.gaze[0];
    double notice = m.react(0);
    double strain = m.squeeze * .033 + .0057 * m.breath * (1. - sat(std::abs(m.squeeze) * 1.5));
    // The pink material can compress. The face translates and rotates as
    // rigid parts, without inheriting any of the shell's stretch.
    put("shell", sizeAt(183., 366., 1. - .684 * strain, 1. + strain));
    Point move = {gaze.x * 3.9, gaze.y * 3.25 - strain * 196. - notice * 3.65 + m.contact * 2.};
    auto tilt = joint(182., 196., m.roll[0]);
    put("whites", tilt * shift(move));
    auto eyes = shift(move + Point{gaze.x * 6.9, gaze.y * 8.8 - notice * 1.2});
    put("irisL", tilt * eyes);
    put("irisR", tilt * eyes);
    put("smile", tilt * shift(gaze.x * 4.95,
                              gaze.y * 2.6 - strain * 128. - notice * 7.3 + m.contact * 3.1 + m.lift * 3.45));
}
inline void Rig::playOrb(const Acting &m, Player put) const {
    auto a = m.gaze[0];
    double tension = m.squeeze * .033 + .0057 * m.breath * (1. - sat(std::abs(m.squeeze) * 1.5));
    auto w = art.w, h = art.h;
    double look = m.react(0), t = m.action;
    put("shell", sizeAt(.5 * w, h - 4., 1. - .684 * tension, 1. + tension));
    auto plane = joint(w * .5, h * .521, m.roll[0]);
    if (model == M::F13) {
        double scan = envelope(t - .13, .23, .22, .42) - envelope(t - .76, .39, .25, .48);
        auto eyes = plane * shift(a.x * 10. + scan * 15., a.y * 14. - tension * 435. - 9. * look);
        put("goldL", eyes * joint(335., 476., scan * 12.3));
        put("goldR", eyes * joint(630., 476., scan * 12.3));
        return;
    }
    bool stone = model == M::F04 || model == M::F10, glasses = model == M::F06 || model == M::F12;
    double lift = (stone ? 8.1 : glasses ? 6.9 : 3.1) * look;
    auto eyes =
        plane * shift((stone ? 7.6 : 4.42) * a.x, 3.02 * a.y - tension * 186. - lift + 1.8 * m.contact);
    auto lower = plane * shift(a.x * 4.67, 2.63 * a.y - tension * 130. - look * 2.8 + 2.7 * m.lift);
    put("sight", eyes);
    if (model == M::F08 || model == M::F03 || model == M::F09) {
        double freedom = model == M::F08 ? 6. : 4.9;
        auto iris = eyes * shift(a.x * freedom, a.y * freedom - .89 * look);
        put("pupilA", iris);
        put("pupilB", iris);
    }
    if (model >= M::F08 && model <= M::F11) {
        double left = envelope(t, .18, .291, .506), right = envelope(t - .299, .23, .45, .484);
        double up = stone ? 10. : 8.;
        put("browA", eyes * shift(-2.2 * left, -up * left) * joint(125., 111., -6.2 * left));
        put("browB", eyes * shift(2.2 * right, -up * right) * joint(242., 111., 6.2 * right));
    }
    auto center = art.get("grin").center();
    if (model == M::F05 || model == M::F11)
        lower = lower * shift(2.8 * look, -3. * look) * about(center, spin(-6.1 * look));
    if (model == M::F09 || model == M::F10 || model == M::F12)
        lower =
            lower * shift(0, 3.1 * look * wave(t * 2.2)) * about(center, spin(3.9 * look * wave(t * 1.73)));
    if (model == M::F03) lower = lower * about(center, spin(6.8 * look));
    put("grin", lower);
}
} // namespace show
