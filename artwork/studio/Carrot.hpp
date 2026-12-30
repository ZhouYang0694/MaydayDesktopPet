#pragma once
namespace show {
namespace gardenclub {
using namespace cue;
constexpr unsigned outlineColor = 0x1c1413;
// The solo and singing carrots keep the supplied pupils, whites and mouth.
// Give the articulated leaves and outfit the same contour as the rabbit.
inline Sprite foliage(bool mic) {
    return graphic(mic ? CGRectMake(58, -4, 311, 239) : CGRectMake(-8, -9, 365, 302), 2, [=](Ctx c) {
        if (mic) {
            CGContextTranslateCTM(c, 71., 6.);
            CGContextScaleCTM(c, .812, .788);
        }
        for (int s : {-1, 1}) {
            auto a = Point{191. + double(s) * 22., 270.};
            auto b = Point{174. + double(s) * 87., 150.};
            ray(c, a, b, 42., outlineColor);
            ray(c, a, b, 21., 0x31980f);
        }
        outline(c,
                "M53 96 C3 98 -14 173 52 201 C55 242 124 249 146 208 C190 187 154 131 105 123 Q78 94 53 96 Z",
                0x41aa14, 11., outlineColor);
        outline(
            c,
            "M98 151 Q84 190 146 200 Q173 231 205 193 Q249 140 213 78 Q209 21 170 17 Q139 12 119 49 C64 20 7 118 98 151 Z",
            0x28950e, 11., outlineColor);
        outline(
            c,
            "M210 159 C182 137 181 97 216 62 C241 -21 357 1 316 93 Q358 117 313 166 Q304 220 246 202 Q208 198 210 159 Z",
            0x39a910, 11., outlineColor);
        pen(c,
            "M107 78 C96 113 159 76 134 126 C114 165 168 134 161 179 M276 52 C253 76 287 86 269 103 Q255 109 271 139 L247 170",
            12, 0x156911);
    });
}
inline Sprite headset(bool right) {
    return graphic(right ? CGRectMake(316, 255, 130, 182) : CGRectMake(-5, 255, 130, 182), 2, [=](Ctx c) {
        if (right) {
            CGContextTranslateCTM(c, 442, 0);
            CGContextScaleCTM(c, -1, 1);
        }
        outline(c, "M102 284 C64 246 12 284 8 349 Q4 425 65 422 Q103 420 108 370 Q120 302 102 284 Z",
                0x1e2b49, 11, outlineColor);
        pen(c, "M75 281 Q35 335 60 411", 15, 0xfff7ef);
    });
}
inline void carrot(Raster &r, Art &a, bool mic) {
    a["greens"] = foliage(mic);
    if (!mic) {
        a["eyeA"] = r.lift(Mask::circle(160.8, 384.2, 21, 33.7));
        a["eyeB"] = r.lift(Mask::circle(208.5, 384.2, 21.3, 33.7));
        a["eyes"] = r.lift(Mask::box(115, 331, 137, 101, 27));
        a["smile"] = r.lift(Mask::box(134, 432, 101, 35, 8));
        auto inset = r.sprite();
        a["root"] = graphic(CGRectMake(14, 237, 340, 333), 2, [=](Ctx c) {
            outline(
                c,
                "M180 250 C268 250 340 329 340 416 C341 498 280 556 187 556 C97 556 27 499 28 416 C29 330 95 251 180 250 Z",
                0xff6502, 12., outlineColor);
            CGContextAddEllipseInRect(c, CGRectMake(46, 269, 276, 263));
            CGContextClip(c);
            stamp(c, inset);
        });
    } else {
        a["eyeA"] = r.lift(Mask::circle(200.9, 323.3, 18.8, 29.5));
        a["eyeB"] = r.lift(Mask::circle(243.3, 323.5, 19.2, 29.6));
        a["eyes"] = r.lift(Mask::box(159, 277, 125, 89, 32));
        a["smile"] = r.lift(Mask::box(177, 366, 90, 31, 7));
        a["phonesL"] = headset(false);
        a["phonesR"] = headset(true);
        a["band"] = graphic(CGRectMake(32, 132, 382, 195), 2, [](Ctx c) {
            pen(c, "M65 292 C76 131 353 116 376 292", 45., outlineColor);
            pen(c, "M65 292 C76 131 353 116 376 292", 24., 0x1e2b49);
        });
        a["knot"] = graphic(CGRectMake(128, 421, 187, 103), 2, [](Ctx c) {
            outline(c, "M214 465 Q145 407 147 472 Q144 530 216 483 Q290 529 290 469 Q291 413 223 464 Z",
                    0xd52632, 10, outlineColor);
            outline(c, "M202 464 Q219 442 237 464 L237 481 Q218 494 202 481 Z", 0xf34338, 8, outlineColor);
        });
        a["mic"] = r.slice("M181 486 L255 486 257 575 178 575 Z");
        auto inset = r.sprite();
        a["root"] = graphic(CGRectMake(53, 193, 337, 306), 2, [=](Ctx c) {
            oval(c, 221, 345, 153, 139, 0xff6502);
            stroke(c, outlineColor, 11.);
            CGContextStrokeEllipseInRect(c, CGRectMake(68, 206, 306, 278));
            clip(c, "M123 264 L215 227 319 268 313 345 299 411 277 428 196 420 127 421 122 348 Z");
            stamp(c, inset);
        });
        a["note"] = note(0xfdc53b, 0x502a1e);
        a["other"] = note(0x3ecad2, 0x192641);
        a["echo"] = echo(0xfee388, 0x17304e);
    }
}
} // namespace gardenclub
inline void Rig::makeMojo(Raster &r) {
    gardenclub::carrot(r, art, model == M::G02);
}
} // namespace show
