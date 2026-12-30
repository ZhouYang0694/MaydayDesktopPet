#pragma once
namespace show {
namespace photo {
using namespace cue;
inline void actors(Art &a, Raster &r, std::vector<Face> &faces) {
    auto add = [&](Point l, Point right, Point mouth, double w, double h, double mw, double tilt = 0.,
                   bool covered = false, bool shy = false) {
        auto &f = faces.emplace_back("p" + std::to_string(faces.size()), l, right, mouth, w * 1.84, w * 1.84,
                                     mw, tilt);
        f.dark = 0x25130e;
        f.motion = 1.62;
        f.vertical = 1.37;
        f.coveredL = f.coveredR = covered;
        f.closed = shy;
        f.build(r, a, Mask::circle(l.x, l.y, w, h, tilt), Mask::circle(right.x, right.y, w, h, tilt),
                Mask::circle(mouth.x, mouth.y, mw * .65, std::max(6., mw * .391), tilt));
    };
    {
        add({62.9, 142.1}, {106.9, 129.1}, {94.7, 152.6}, 7., 10.3, 28., -18., true);
        add({179.4, 159.2}, {225.3, 145.8}, {209.7, 169.8}, 7., 10.7, 20.6, -16., true);
        add({295.7, 115.7}, {344.3, 114.5}, {322., 133.9}, 7.54, 11.9, 25.);
        auto &f =
            faces.emplace_back("visor", Point{409, 132}, Point{453, 132}, Point{439, 159}, 12., 12., 17., 1.);
        f.mouthOnly = true;
        f.motion = 1.3;
        f.build(r, a, Mask::box(1, 1, 1, 1), Mask::box(2, 2, 1, 1), Mask::box(426, 152, 26, 13, 5));
        add({526.8, 146.3}, {562.9, 151.4}, {544., 173.7}, 6.6, 10.6, 19., 8.);
    }
}
inline void heroes(Raster &r, Art &a) {
    a["mask"] = r.slice("M14 77 L29 43 83 22 Q104 28 91 78 L61 93 43 110 Q10 120 14 77 Z", 12);
    a["gauntlet"] = r.slice("M137 207 L149 177 Q174 170 183 208 L203 211 190 241 Q173 255 143 229 Z", 13);
    a["wrap"] = r.slice("M381 128 Q386 116 423 121 L481 125 485 150 382 145 Z", 7);
    a["belt"] = r.slice("M304 173 Q329 153 351 175 L379 177 375 215 357 219 339 207 315 210 303 194 Z", 7);
    a["gear"] = r.lift(Mask::circle(555.8, 43.8, 20.9, 20.6));
    a["hand"] = r.slice("M571 170 Q597 148 606 174 L605 201 577 201 Z", 6);
    a["base"] = r.sprite();
    a["shine"] = blush({0., 0.}, 27., 12., 0x9fefff, .89);
    a["warm"] = blush({0., 0.}, 33., 28., 0xffbb3e, .83);
    a["glint"] = star(0xffeda7, 0xffc450);
    a["glyph"] = graphic(CGRectMake(-53, -53, 106, 106), 3, [](Ctx c) {
        for (int i = 0; i < 2; i++) {
            stroke(c, 0xffdf8e, 1.55);
            double u = 47. - i * 8.3;
            CGContextStrokeEllipseInRect(c, CGRectMake(-u, -u, 2 * u, 2 * u));
        }
        for (int i = 0; i < 8; i++) {
            auto j = spin(45 * i);
            ray(c, j({0, -39}), j({0, -47}), 2.6, 0xfff7da);
            oval(c, j({0, -33}).x, j({0, -33}).y, 2.7, 2.7, 0xffe0b3);
        }
        pen(c, "M25 -25 L0 34 -25 -25 34 0 -25 25 0 -34 25 25 -34 0 Z", 1.8, 0xffedac);
    });
    a["hundred"] = graphic(CGRectMake(-41, -30, 82, 60), 3, [](Ctx c) {
        outline(c, "M-36 -20 Q0 -27 36 -20 L35 22 Q3 16 -35 22 Z", 0xe85445, 3.1, 0xffcc86);
        pen(c, "M-23 -5 L-17 -10 -17 9 M-22 9 L-13 9", 3.6, 0xfff5d4);
        stroke(c, 0xfff5d4, 3.6);
        for (int x : {-8, 10})
            CGContextStrokeEllipseInRect(c, CGRectMake(x, -10, 12, 19));
    });
}
} // namespace photo
inline void Rig::makePhoto(Raster &r) {
    photo::actors(art, r, faces);
    photo::heroes(r, art);
}
} // namespace show
