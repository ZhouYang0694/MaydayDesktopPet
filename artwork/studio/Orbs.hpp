#pragma once
namespace show {
inline void Rig::makeBall(Raster &r) {
    art["irisL"] = r.lift(Mask::circle(151.6, 166.7, 20.6, 35.7, -1));
    art["irisR"] = r.lift(Mask::circle(212.8, 166.7, 20.5, 35.7, 1));
    auto white = Mask::circle(148.2, 166.3, 34., 51.);
    auto other = Mask::circle(215.8, 166.3, 34., 51.);
    CGPathAddPath(white.path.get(), nullptr, other.path.get());
    art["whites"] = r.lift(white);
    art["smile"] = r.lift(Mask::box(121, 228, 122, 37, 12));
    art["shell"] = r.sprite();
}
inline void Rig::makeOrb(Raster &r) {
    auto take = [&](const char *name, double x, double y, double w, double h, double corner = 4.) {
        art[name] = r.lift(Mask::box(x, y, w, h, corner));
    };
    if (model == M::F13) {
        for (int side = 0; side < 2; side++) {
            double x = side ? 629.5 : 335.;
            art[side ? "goldR" : "goldL"] = r.lift(Mask::circle(x, 476.4, 135.7, 136.5));
        }
    } else {
        if (model == M::F08 || model == M::F09 || model == M::F10 || model == M::F11) {
            switch (model) {
                case M::F08:
                    art["browA"] = r.lift(Mask("M73 76 L171 76 171 121 131 123 115 136 74 136 Z"));
                    art["browB"] = r.lift(Mask("M197 75 L295 75 295 135 254 135 235 124 197 118 Z"));
                    break;
                case M::F09:
                    take("browA", 71, 73, 92, 56);
                    take("browB", 204, 72, 92, 56);
                    break;
                case M::F10:
                    art["browA"] = r.lift(Mask("M64 91 L167 91 167 126 128 130 90 146 64 146 Z"));
                    art["browB"] = r.lift(Mask("M202 90 L302 90 302 147 276 147 239 130 202 124 Z"));
                    break;
                default:
                    take("browA", 54, 78, 119, 53);
                    take("browB", 190, 76, 120, 55);
            }
        }
        switch (model) {
            case M::F08:
                art["pupilA"] = r.lift(Mask::circle(153.5, 176.5, 20.1, 36.1));
                art["pupilB"] = r.lift(Mask::circle(214.8, 176.5, 20.3, 36.1));
                take("sight", 115, 124, 139, 105, 19);
                take("grin", 122, 238, 124, 39);
                break;
            case M::F03:
            case M::F09: {
                bool old = model == M::F09;
                art["pupilA"] = r.lift(Mask::circle(old ? 133.9 : 131.9, old ? 173.7 : 171.4, 23.6, 23.6));
                art["pupilB"] = r.lift(Mask::circle(old ? 235.8 : 233.7, old ? 171.6 : 171.4, 23.6, 23.6));
                if (old)
                    art["sight"] =
                        r.lift(Mask("M94 133 L273 133 273 212 216 211 201 202 162 202 150 212 94 212 Z"));
                else
                    take("sight", 94, 133, 180, 76, 18);
                if (old)
                    art["grin"] = r.lift(Mask("M74 267 Q125 201 173 203 Q242 197 299 265 L303 299 74 299 Z"));
                else
                    take("grin", 118, 226, 114, 43);
                break;
            }
            case M::F04:
            case M::F10: {
                take("sight", 140, 131, 88, 51, 13);
                if (model == M::F10)
                    take("grin", 46, 197, 271, 77, 24);
                else
                    take("grin", 96, 194, 172, 48);
                break;
            }
            case M::F05:
            case M::F11: {
                if (model == M::F05) {
                    art["sight"] = r.lift(Mask("M76 135 L281 114 287 171 244 184 160 197 71 201 Z"));
                    take("grin", 139, 190, 111, 77, 12);
                } else {
                    take("sight", 79, 146, 205, 56, 12);
                    take("grin", 139, 203, 111, 78, 12);
                }
                break;
            }
            case M::F06:
            case M::F12: {
                if (model == M::F12) {
                    // One narrow seam separates the moustache from the rim.
                    auto original = r;
                    take("sight", 72, 101, 228, 116, 12);
                    r = original;
                    take("grin", 45, 217, 278, 75, 7);
                    r = std::move(original);
                    r.lift(Mask::box(44, 101, 280, 193, 19));
                } else {
                    take("grin", 156, 231, 60, 43);
                    take("sight", 73, 105, 228, 123, 12);
                }
                break;
            }
            default:
                abort();
        }
    }
    art["shell"] = r.sprite();
}
} // namespace show
