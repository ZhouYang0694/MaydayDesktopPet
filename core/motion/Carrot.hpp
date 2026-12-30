#pragma once
namespace show {
namespace gardenclub {
using namespace cue;
inline void sing(const Acting &m, Player put, bool mic) {
    double t = m.action, p = m.react(0), b = m.breath, beat = p * wave(1.91 * t - .11);
    double dp = m.squeeze * .030 + .0115 * b;
    auto g = m.gaze[0];
    double roll = m.roll[0], x = mic ? 221. : 184., y = mic ? 330. : 391.;
    double tilt = mic ? 4.3 * beat : 5.8 * p * m.idxDirection(0), base = mic ? 482. : 554.;
    auto whole = lean({x, base}, tilt * .65 + .9 * g.x, 0., mic ? -4.2 * p : 0.);
    auto body = whole * sizeAt(x, base, 1. - .37 * dp, 1. + dp);
    double swing = mic ? beat * 7.1 : -9.7 * p * m.idxDirection(0) + p * wave(1.43 * t) * 7.2;
    auto leaves =
        body * shift(0., 9.5) * joint(x, mic ? 207. : 252., swing + 2.2 * b - 1.73 * g.x - 4.35 * m.lift);
    if (mic) {
        put("mic", whole);
        put("band", body * shift(0., -2.1 * p + 2.1 * beat));
    }
    put("greens", leaves);
    put("root", body);
    auto f = whole * lean({x, y}, roll, 4.3 * g.x, 4.4 * g.y - 157. * dp - 4.1 * p);
    auto iris = f * shift(3.4 * g.x, 4.1 * g.y - 1.7 * p);
    put("eyes", f);
    put("eyeA", iris);
    put("eyeB", iris);
    put("smile", f * shift(1. * g.x, -1.9 * p + 1.7 * beat));
    if (mic) {
        put("phonesL", body * shift(-3.9 * p, 4.7 * beat) * joint(69, 278, 3.7 * beat));
        put("phonesR", body * shift(3.9 * p, -4.7 * beat) * joint(368, 278, -4.2 * beat));
        put("knot", body * joint(217, 471, 10.87 * beat + .9 * b));
        for (int i = 0; i < 4; i++) {
            floatNote(put, body, i % 2 ? Point{354., 259.} : Point{81., 246.}, t - .16 - .41 * i,
                      i % 2 ? 44. : -43., -110., .99, .88, i % 2 ? "other" : "note");
            beatRings(put, body, i % 2 ? Point{433, 341} : Point{3, 341}, i % 2 ? -7. : 187.,
                      t - .1 - .41 * i, .407, .72);
        }
    }
}
} // namespace gardenclub
inline void Rig::mojo(const Acting &m, Player put) const {
    gardenclub::sing(m, put, model == M::G02);
}
} // namespace show
