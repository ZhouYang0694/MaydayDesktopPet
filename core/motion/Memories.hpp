#pragma once
namespace show {
namespace moments {
using namespace cue;
inline void banners(const Acting &m, Player put, const std::vector<Face> &faces) {
    double t = m.action, p = m.react(1), beat = p * wave(1.43 * t);
    auto body = sizeAt(284, 499, 1. - .009 * m.squeeze, 1. + .022 * m.squeeze + .0042 * m.breath);
    auto chest = body * lean({284, 423}, 2.19 * beat, .93 * beat, -3.7 * p);
    auto head = chest * lean({284, 268}, 3.1 * m.gaze[1].x - 3.5 * beat, 4.1 * m.gaze[1].x,
                             2.1 * m.gaze[1].y - 3.5 * m.breath);
    Matrix sign[3];
    sign[1] = head;
    for (int i : {0, 2}) {
        double a = m.react(i), phase = wave(1.43 * m.local(i) + (i ? .53 : .03));
        double hi = a * (28. + 22. * phase) * (m.hit == i ? 1.21 : .87);
        double side = i ? 1. : -1.;
        Point hand = i ? Point{414., 278.} : Point{142., 278.};
        Point shoulder = i ? Point{347., 301.} : Point{214., 301.};
        auto arm = chest * about(shoulder, spin(-side * hi * .305));
        auto board = arm * lean(hand, side * (hi * .21 + 4.5 * phase * a) + 3.2 * m.gaze[i].x, side * 3.4 * a,
                                -hi * .32 + 1.5 * m.breath);
        sign[i] = board;
        Point start = chest(shoulder), grip = board(hand);
        auto d = grip - start;
        auto along = shift(start) * spin(std::atan2(d.y, d.x) / rad(1.));
        put("sleeve", along * stretch(length(d) / 74., side));
    }
    put("flap", chest);
    put("coat", chest);
    put("center", head);
    faces[1].express(put, head, m.gaze[1], m.blink[1], envelope(m.local(1) - .37, .13, .43, .23), .64 * p,
                     .42 * p);
    for (int i : {0, 2}) {
        auto board = sign[i];
        double a = m.react(i);
        put(i ? "right" : "left", board);
        faces[i].express(put, board, m.gaze[i], m.blink[i], envelope(m.local(i) - .17, .21, .41, .26),
                         .41 * a, .32 * a);
        sparkle(put, "glint", board, i ? Point{530, 78} : Point{31., 87}, m.local(i) - .28, .87, .61);
    }
}
} // namespace moments
inline void Rig::story(const Acting &m, Player put) const {
    moments::banners(m, put, faces);
}
} // namespace show
