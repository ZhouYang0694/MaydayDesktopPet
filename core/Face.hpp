#pragma once
#include "Acting.hpp"
#ifdef MAYDAY_STUDIO
#include "../artwork/studio/Expressions.hpp"
#endif
namespace show {
struct Face {
    std::string prefix;
    Point eye[2], lip;
    double width[2], lipW, angle, lipSlope;
    double motion = 2., vertical = 1.5;
    bool coveredL = false, coveredR = false, closed = false, mouthOnly = false, shutL = false, shutR = false;
    bool clay = true;
    unsigned dark = 0x281718;
    Face() = default;
    Face(const std::string &key, Point a, Point b, Point mouth, double wa, double wb, double wm,
         double slope = 999)
        : prefix(key), eye{a, b}, lip(mouth), width{wa, wb}, lipW(wm) {
        angle = std::atan2(b.y - a.y, b.x - a.x) / rad(1);
        lipSlope = slope > 900 ? angle : slope;
    }
    std::string part(const char *s) const { return prefix + s; }
#ifdef MAYDAY_STUDIO
    void build(Raster &sheet, Art &store, const Mask &l, const Mask &r, const Mask &m,
               bool smileTeeth = false) {
        if (!mouthOnly) {
            store[part("left")] = sheet.cut(l, 0, true, true);
            store[part("right")] = sheet.cut(r, 0, true, true);
            double thick = clay ? .214 : .198;
            store[part("lidL")] = eyelid(eye[0], width[0], dark, width[0] * thick);
            store[part("lidR")] = eyelid(eye[1], width[1], dark, width[1] * thick);
        }
        store[part("lip")] = sheet.cut(m, 0, true, true);
        store[part("open")] = song(lip, lipW, lipW * .709, dark, smileTeeth, clay);
        for (int side = 0; side <= 1; side++) {
            auto v = spin(angle)({(side ? 1. : -1.) * width[side] * .555, width[side] * .789});
            Point at = eye[side] + v;
            store[part(side ? "flushR" : "flushL")] =
                blush(at, width[side] * .811, width[side] * .444, 0xf56c6b, clay ? .52 : .55);
        }
    }
#endif
    void express(Player put, Matrix head, Point gaze, double blink, double smile, double open, double warmth,
                 double up = 0., double eyesWide = 0.) const {
        auto aim = Point{gaze.x * motion, gaze.y * vertical};
        for (int side = 0; side < 2; ++side) {
            Point o = eye[side];
            bool hidden = side ? coveredR : coveredL;
            if (!mouthOnly) {
                bool shut = closed || (side ? shutR : shutL);
                double close = shut ? 0. : std::max(sat(blink), sat(smile));
                double aperture = std::max(.05, 1. - close + .065 * eyesWide);
                double shy = closed ? 1.1 * warmth : width[side] * .075 * warmth;
                Point delta = aim * (hidden ? .31 : 1.);
                delta.y -= shy;
                if (hidden) delta.y = std::max(-.54, delta.y);
                auto cover = hidden ? 1. - ease((close - .07) / .7) : 1. - ease((close - .24) / .72);
                auto pos = head * shift(delta);
                Matrix pivot = about(o, spin(angle) * stretch(1. + .02 * eyesWide, aperture) * spin(-angle));
                put(part(side ? "right" : "left"), pos * pivot, cover);
                if (!shut) put(part(side ? "lidR" : "lidL"), pos * about(o, spin(angle)), 1. - cover);
            }
            put(part(side ? "flushR" : "flushL"), head * shift(aim * .47), warmth * .85);
        }
        Point lips = {aim.x * .49, aim.y * .37 - up};
        auto mobile = head * shift(lips);
        open = sat(open);
        double transition = ease(open / .32);
        // Converge on a single line before opening. A cross-fade alone leaves
        // the resting smile visible beneath a half-open singing mouth.
        auto rest = about(lip, spin(lipSlope) * stretch(1. - .15 * transition, 1. - .84 * transition) *
                                   spin(-lipSlope));
        put(part("lip"), mobile * rest, 1. - transition * transition);
        auto vocal = about(lip, spin(lipSlope) * stretch(.78 + .20 * open, .095 + .92 * open));
        put(part("open"), mobile * vocal, transition * (2. - transition));
    }
};
} // namespace show
