#pragma once
namespace show {
namespace moments {
using namespace cue;
inline Face &inkFace(std::vector<Face> &list, std::string prefix, Point eyeA, Point eyeB, Point lip,
                     double size, double mouth) {
    auto &f = list.emplace_back(prefix, eyeA, eyeB, lip, size, size, mouth);
    f.clay = false;
    f.dark = 0x0c0708;
    f.motion = size * .075;
    f.vertical = size * .051;
    return f;
}
inline void signs(Raster &r, Art &a, std::vector<Face> &faces) {
    auto pair = [&](int i, Point left, Point right, Point lips, double span, Mask mouth) {
        auto &f = inkFace(faces, "g" + std::to_string(i), left, right, lips, span, 24.);
        f.motion = span * .051;
        f.vertical = span * .051;
        f.build(r, a, Mask::circle(left.x, left.y, span * .57, span * .576),
                Mask::circle(right.x, right.y, span * .57, span * .576), mouth);
    };
    pair(0, {81.7, 139.8}, {145.2, 121.7}, {121., 158.}, 21., Mask("M104 158 L132 146 136 161 106 171 Z"));
    pair(1, {239.2, 237.2}, {328.1, 237.}, {284., 278.}, 31.5, Mask::box(264, 266, 39, 22, 7));
    pair(2, {428.7, 122.9}, {492.5, 140.1}, {451., 161.}, 21.6, Mask("M436 150 L467 158 463 174 430 166 Z"));
    a["left"] = r.slice(
        "M0 0 L215 0 210 118 Q195 186 139 198 L156 247 Q176 254 174 278 L168 303 178 344 120 356 101 318 96 253 118 240 104 208 0 216 Z");
    a["right"] =
        r.slice("M363 0 L580 0 580 355 380 355 393 304 384 280 Q384 249 407 246 L425 198 Q364 181 363 110 Z");
    auto source = r.slice("M169 0 L400 0 399 255 371 281 360 278 Q284 342 204 278 L168 276 Z", 4);
    a["center"] = graphic(CGRectMake(160, 69, 245, 249), 3, [=](Ctx c) {
        oval(c, 280, 199, 113, 96, 0x0c0809);
        oval(c, 280, 199, 106, 90, 0x604f48);
        stamp(c, source);
    });
    r.slice("M0 78 L148 78 255 287 226 335 209 359 0 361 Z");
    r.slice("M454 63 L571 63 571 363 358 353 343 335 313 286 Z");
    // One continuous curved sleeve from the shoulder to the cuff. Its
    // longitudinal axis is anchored to the moving grip by the performer.
    a["sleeve"] = graphic(CGRectMake(-32, -36, 132, 93), 3, [](Ctx c) {
        outline(c, "M-12 -24 Q-2 -29 18 -19 Q39 -4 56 -19 L77 -20 82 17 Q32 54 -14 22 Q-36 5 -12 -24 Z",
                0xe0c7a1, 6., 0x0e0808);
        outline(c, "M50 -15 Q59 -19 65 -25 L87 12 Q76 21 62 28 Z", 0xfff4e3, 5., 0x0e0808);
    });
    a["flap"] = graphic(CGRectMake(227, 278, 115, 49), 2, [](Ctx c) { oval(c, 285, 300, 53, 23, 0xb29672); });
    a["coat"] = r.sprite();
    a["glint"] = star();
}
} // namespace moments
inline void Rig::makeStory(Raster &r) {
    moments::signs(r, art, faces);
}
} // namespace show
