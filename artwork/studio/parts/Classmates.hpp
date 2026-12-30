#pragma once
namespace show::studio {
inline void Workshop::seats() {
    face(0, {139, 81}, {}, 5.6, 6.8, {155, 98}, 8, 3.9);
    face(1, {271, 90}, {295, 86}, 5.1, 5.3, {285, 105}, 7.8, 3.5);
    face(2, {394, 86}, {418, 83}, 5.3, 5.4, {403, 101}, 8.3, 3.9);
    face(3, {522, 88}, {543, 85}, 4.85, 5.5, {533, 104}, 7.5, 3.2);
    face(4, {}, {669, 87}, 5.8, 6.3, {681, 103}, 8, 3.6);
    take("pick", "M191 137 L221 132 284 185 306 209 292 231 262 213 255 201 207 190 188 171 Z", 13);
    take("sound", "M402 231 Q415 207 434 225 L434 266 415 282 402 264 Z", 9);
    take("legs", "M357 279 L380 272 421 278 444 265 462 354 388 372 356 334 Z", 10);
    take("front", "M317 134 L314 41 310 0 447 0 441 111 Q414 138 400 123 L385 138 334 136 Z", 9);
    take("right", "M573 0 L716 0 711 121 674 135 648 120 584 106 Z", 8);
    rest();
    a["shelf"] = graphic(CGRectMake(46, 213, 694, 83), 1, [](Ctx c) {
        garden::outline(c, "M52 237 Q54 224 74 221 L719 221 Q734 224 734 237 L734 286 51 286 Z", 0x343440, 5,
                        0x17151a);
        cue::pen(c, "M55 244 L732 244", 4, 0x7a7072);
        for (int i = 0; i < 39; i++)
            cue::ray(c, {65. + 17 * i, 272}, {70. + 17 * i, 272}, 4, 0xffd59d);
    });
    notes();
}
inline void Workshop::school() {
    face(0, {190, 139}, {220, 133}, 6.7, 6, {205, 151}, 8, 4, -13);
    face(1, {286, 138}, {319, 131}, 5.1, 6, {304, 152}, 8.5, 3.8, -9);
    face(2, {391, 133}, {421, 129}, 5, 6, {405, 147}, 8.8, 4);
    face(3, {486, 138}, {518, 133}, 5, 5, {500, 152}, 7.4, 3.7);
    face(4, {590, 135}, {621, 129}, 6.6, 6.6, {609, 147}, 8.1, 3.5);
    take("shoe", "M210 294 L249 309 251 360 196 362 201 332 Z", 15);
    take("sneaker", "M336 286 Q361 303 385 311 L365 371 322 353 318 321 Z", 15);
    take("fret", "M655 175 L664 157 672 74 691 28 717 45 693 111 686 143 663 196 Z", 13);
    take("mic", "M119 277 Q142 222 162 243 L161 267 130 287 Z", 9);
    rest();
    a["led"] = graphic(CGRectMake(-10, -7, 20, 14), 2, [](Ctx c) {
        oval(c, 0, 0, 9, 6, 0x497ee7, .76);
        oval(c, 0, 0, 5.2, 4.5, 0x9beeff);
        oval(c, 0, 0, 3.3, 3.4, 0xffffff);
    });
    a["flash"] = graphic(CGRectMake(6, 5, 788, 396), 1, [](Ctx c) {
        Mask shell("M23 333 L24 208 C53 -59 755 -65 776 198 L781 342 792 358 791 398 5 398 5 357 Z");
        CGContextAddPath(c, shell.path.get());
        CGContextClip(c);
        fill(c, 0xfffbed);
        CGContextFillRect(c, CGRectMake(4, 3, 792, 399));
    });
}
inline void Workshop::graduation() {
    face(0, {192, 89}, {227, 83}, 5.9, 6.3, {211, 106}, 7.1, 3.4);
    face(1, {282, 97}, {319, 92}, 5.6, 5.9, {301, 113}, 9, 4);
    face(2, {368, 94}, {405, 95}, 6.2, 6, {388, 113}, 9.3, 3.7);
    face(3, {476, 94}, {509, 88}, 6.5, 6.7, {494, 107}, 9.4, 4.4);
    face(4, {570, 83}, {604, 74}, 5.8, 6.2, {586, 97}, 9, 5.5, -12);
    take(
        "mic",
        "M260 192 L269 145 Q284 127 295 151 L299 166 332 187 349 177 351 198 Q348 224 316 207 L288 191 280 211 268 210 Z",
        15);
    take("left", "M132 0 L248 0 248 118 236 127 216 126 191 125 152 141 Z", 10);
    take("right", "M528 4 L669 -8 651 108 614 114 581 115 539 107 535 77 Z", 9);
    rest();
    stars();
}
inline void Workshop::park() {
    // Silhouette boundaries stay with the performers, while the moon is a
    // separate plane, reconstructed behind the cast for solo selection.
    const auto w = r.w, h = r.h;
    std::vector<int> flood;
    auto outside = [&](int q) {
        auto &p = r.pixels[q];
        if (p.a == 0 || p.r < .53 * p.a || p.g < .23 * p.a || p.b > .64 * p.a) return;
        p = {};
        flood.push_back(q);
    };
    for (int i = 0; i < w * h; i += 1) {
        int u = int((i % w) / scale), v = int((i / w) / scale);
        if ((v < 128 || (u > 317 && u < 480 && v < 151)) && r.pixels[i].a > 0) {
            r.pixels[i] = {};
            flood.push_back(i);
        } else if (v >= 128 && (u == 453 || u == 555))
            outside(i);
    }
    for (size_t n = 0; n < flood.size(); ++n) {
        int i = flood[n], j = i % w;
        if (j) outside(i - 1);
        if (j < w - 1) outside(i + 1);
        if (i >= w) outside(i - w);
        if (i + w < w * h) outside(i + w);
    }
    a["moon"] = graphic(CGRectMake(185, -3, 431, 438), 2, [](Ctx c) {
        CGFloat values[] = {1., .80, .36, 1., 1., .58, .18, 1., .98, .38, .075, 1.}, p[] = {0, .71, 1};
        auto g = CGGradientCreateWithColorComponents(colors(), values, p, 3);
        CGContextAddEllipseInRect(c, CGRectMake(188, 1, 425, 426));
        CGContextClip(c);
        CGContextDrawRadialGradient(c, g, {399, 231}, 0, {399, 214}, 219, kCGGradientDrawsAfterEndLocation);
        CGGradientRelease(g);
        cue::pen(
            c,
            "M364 146 L337 146 337 78 400 125 463 78 463 146 424 146 400 127 379 146 364 146 M363 145 L400 48 438 146",
            6.7, 0xffffff);
        cue::pen(c,
                 "M379 23 C379 8 399 11 393 22 L379 34 395 34 M419 14 L406 14 405 23 C429 13 420 44 405 32",
                 5.7, 0xffffff);
    });
    face(0, {181, 208}, {206, 205}, 4.9, 5, {200, 220}, 7, 3);
    face(1, {283, 208}, {315, 204}, 5, 5, {296, 222}, 8, 4);
    face(2, {391, 212}, {416, 207}, 5, 5, {405, 225}, 7, 3.5);
    face(3, {488, 206}, {516, 206}, 5.5, 5.5, {502, 221}, 8, 3.5);
    face(4, {603, 209}, {631, 204}, 5, 5, {615, 221}, 9, 4.7);
    take("wave0", "M96 126 L139 126 163 214 136 234 116 204 Z", 5);
    take("wave1", "M211 130 L244 129 242 154 259 199 239 207 214 161 Z", 2);
    for (int i = 0; i < 5; i++) {
        double u[] = {86, 231, 358, 454, 556}, right[] = {231, 358, 454, 556, 673};
        cut("p" + std::to_string(i), Mask::box(u[i], 120, right[i] - u[i], 335));
        isolate("p" + std::to_string(i));
    }
}
inline Sprite shirt(double x, double y, double font, double angle) {
    // Garment coordinates are independent of the source raster. Each print
    // has seven real lines, including the audience in the final line.
    return graphic(CGRectMake(x - 12, y - 8, 71, 85), 5, [=](Ctx c) {
        CGContextTranslateCTM(c, x, y);
        CGContextRotateCTM(c, rad(angle));
        CGContextScaleCTM(c, 1, -1);
        CGContextSetTextMatrix(c, CGAffineTransformIdentity);
        auto f = CTFontCreateWithName(CFSTR("Helvetica-Bold"), font, nullptr);
        int row = 0;
        for (NSString *name in
             @[ @"Mayday is", @"Monster", @"Stone", @"Masa", @"Ming", @"Ashin", @"and you" ]) {
            auto line = [[NSAttributedString alloc]
                initWithString:name
                    attributes:@{
                        (__bridge NSString *)kCTFontAttributeName : (__bridge id)f,
                        (__bridge NSString *)kCTForegroundColorFromContextAttributeName : @YES
                    }];
            auto text = CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)line);
            CGContextSetTextPosition(c, 0, -row * font * 1.04 - font * .77);
            fill(c, 0xfffcf7);
            CTLineDraw(text, c);
            CFRelease(text);
            row++;
        }
        CFRelease(f);
    });
}
inline void Workshop::parkseat() {
    face(0, {105, 257}, {135, 252}, 5.8, 5.9, {125, 275}, 8.6, 4);
    face(1, {220, 277}, {252, 272}, 5.7, 5.7, {239, 290}, 8, 4, -8);
    face(2, {341, 270}, {374, 268}, 5.9, 5.6, {358, 284}, 8.5, 3.7);
    face(3, {512, 274}, {543, 269}, 5.9, 5.9, {529, 286}, 8.6, 3.6);
    face(4, {669, 261}, {698, 264}, 5.6, 5.7, {680, 279}, 5, 5.3);
    a["print0"] = shirt(98, 313, 8.46, .4);
    a["print1"] = shirt(210, 317, 7.03, 1.7);
    a["print2"] = shirt(328, 315, 5.08, -8.8);
    a["print3"] = shirt(512, 317, 8.02, -4.4);
    a["print4"] = shirt(659, 311, 8.05, 8.4);
    // The pointing sleeve and wrist occlude the print, including on a tap.
    take(
        "point",
        "M316 356 L336 348 342 354 377 336 Q383 325 414 325 Q422 328 413 334 L405 337 401 350 387 353 Q344 382 328 381 L317 369 Z",
        9);
    take("wave", "M605 262 L640 244 655 267 653 291 640 302 635 318 615 316 607 288 Z", 7);
    take("foot", "M683 451 Q707 437 746 452 L739 519 688 519 Z", 22);
    take("pair", "M343 458 L388 444 Q411 451 413 504 L350 513 Z", 24);
    take("paw", "M305 190 Q308 163 337 182 L352 204 333 221 302 206 Z", 8);
    rest();
    a["eye"] = graphic(CGRectMake(-7, -7, 14, 14), 2, [](Ctx c) { oval(c, 0, 0, 5.1, 5.8, 0xd6fffa); });
    a["switch"] = graphic(CGRectMake(426, 323, 30, 31), 3, [](Ctx c) {
        oval(c, 441, 339, 11, 11, 0xfd563a);
        oval(c, 441, 339, 8, 8, 0xffbc55);
        oval(c, 439, 337, 3, 2, 0xfff2bf);
    });
    a["echo"] = cue::echo(0xffdf79, 0x8b4117);
    stars();
}
} // namespace show::studio
