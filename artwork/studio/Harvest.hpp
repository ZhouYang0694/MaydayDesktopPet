#pragma once
namespace show {
namespace garden {
constexpr unsigned ink = 0x231914, white = 0xfffbf6, red = 0xd9342d;
inline void outline(Ctx c, const char *shape, unsigned color, double weight = 0., unsigned edge = ink) {
    Mask s(shape);
    CGContextBeginPath(c);
    CGContextAddPath(c, s.path.get());
    fill(c, color);
    if (weight > 0.) stroke(c, edge, weight);
    CGContextDrawPath(c, weight > 0 ? kCGPathFillStroke : kCGPathFill);
}
inline void stamp(Ctx c, const Sprite &s) {
    CGContextSaveGState(c);
    CGContextTranslateCTM(c, s.rect.origin.x, CGRectGetMaxY(s.rect));
    CGContextScaleCTM(c, 1., -1.);
    CGContextDrawImage(c, CGRectMake(0, 0, s.rect.size.width, s.rect.size.height), s.image.get());
    CGContextRestoreGState(c);
}
inline void clip(Ctx c, const char *path) {
    Mask s(path);
    CGContextBeginPath(c);
    CGContextAddPath(c, s.path.get());
    CGContextClip(c);
}
inline void ground(Art &a) {
    // The near edge of soil covers the same part of the orange at all times.
    // A back lip, hollow and contact shade sit at ground level behind it.
    a["hollow"] = graphic(CGRectMake(19, 478, 206, 64), 2, [](Ctx c) {
        outline(
            c,
            "M28 518 C35 501 51 500 63 500 Q78 484 101 490 C118 484 132 491 145 491 Q163 486 178 499 Q203 497 214 523 L204 535 33 532 Z",
            0x96511e, 9.2);
        oval(c, 119, 518, 85, 19.2, ink);
        oval(c, 119, 521, 76, 14.8, 0x2f170b);
        oval(c, 92, 495, 8, 2.8, 0xad6730);
        oval(c, 150, 496, 6, 2.6, 0xad6730);
    });
    a["groundShade"] = blush({125, 516}, 99, 20, 0x281201, .76);
    a["dirtA"] = graphic(CGRectMake(-12, -11, 24, 22), 3, [](Ctx c) {
        outline(c, "M-7 4 Q-11 -6 -2 -7 C4 -9 10 -4 8 2 Q6 10 -3 7 Z", 0x944e1d, 4.);
    });
    a["dirtB"] = graphic(CGRectMake(-8, -9, 16, 18), 3,
                         [](Ctx c) { outline(c, "M-6 1 Q-4 -8 3 -5 Q9 0 3 5 Q-3 8 -6 1 Z", 0x8e4819, 3.3); });
}
inline void clothes(Art &a, const Raster &r) {
    auto take = [&](const char *path) {
        auto temp = r;
        return temp.slice(path);
    };
    // Complete the back shoe and waistband underneath the moving sweater.
    const auto shoes = take(
        "M227 456 L247 452 259 412 305 419 370 421 443 413 Q439 432 418 452 L399 507 393 562 249 562 242 530 218 523 Q232 483 227 456 Z");
    a["boots"] = graphic(CGRectMake(186, 391, 268, 173), 2, [&](Ctx c) {
        outline(c, "M246 507 L247 466 Q245 443 256 425 L315 438 306 506 Z", white, 10.8);
        outline(
            c,
            "M205 519 C194 499 207 467 224 462 Q229 453 241 459 C249 439 277 447 278 465 L269 540 Q224 542 205 519 Z",
            0xb47036, 10.);
        outline(
            c,
            "M251 438 L278 398 Q373 402 444 397 C443 437 417 459 390 487 Q354 449 305 451 Q274 433 251 438 Z",
            0x254e75, 10.);
        stamp(c, shoes);
        outline(c, "M213 482 Q215 468 232 463 L240 475 234 530 Q212 524 207 507 Q206 494 213 482 Z",
                0xb47036);
    });
    a["tail"] = graphic(CGRectMake(400, 397, 86, 84), 2, [&](Ctx c) {
        oval(c, 444, 439, 38, 37, ink);
        oval(c, 444, 438, 26.5, 26., white);
        stamp(c, take("M440 399 L489 399 489 480 424 480 421 458 Q440 430 440 399 Z"));
    });
    // Stripes continue behind the raised arm. The shirt's hem follows the original.
    a["shirt"] = graphic(CGRectMake(249, 261, 212, 164), 3, [](Ctx c) {
        const char *path =
            "M266 402 C278 365 266 326 288 299 C315 294 356 268 396 297 C422 317 423 352 442 380 Q448 390 447 404 C390 417 320 414 266 402 Z";
        CGContextSaveGState(c);
        clip(c, path);
        fill(c, red);
        CGContextFillRect(c, CGRectMake(250, 258, 215, 172));
        outline(c, "M251 310 Q330 317 425 301 L444 326 Q332 340 252 332 Z", white);
        outline(c, "M249 352 C316 362 383 363 444 351 L450 376 C383 385 306 388 245 377 Z", white);
        CGContextRestoreGState(c);
        Mask s(path);
        stroke(c, ink, 10.75);
        CGContextAddPath(c, s.path.get());
        CGContextStrokePath(c);
    });
    a["sleeve"] = graphic(CGRectMake(259, 274, 138, 134), 3, [](Ctx c) {
        const char *shape =
            "M272 303 C306 296 338 279 362 286 C385 294 384 332 373 361 Q357 379 289 390 Q285 391 281 382 L267 367 261 317 272 303 Z";
        CGContextSaveGState(c);
        clip(c, shape);
        fill(c, red);
        CGContextFillRect(c, CGRectMake(258, 269, 142, 140));
        outline(c, "M298 292 C321 318 334 358 322 391 L346 386 C357 350 347 310 322 284 Z", white);
        CGContextRestoreGState(c);
        stroke(c, ink, 10.35);
        CGContextMoveToPoint(c, 372, 361);
        CGContextAddCurveToPoint(c, 355, 377, 309, 386, 289, 390);
        CGContextAddQuadCurveToPoint(c, 285, 391, 281, 382);
        CGContextMoveToPoint(c, 272, 303);
        CGContextAddCurveToPoint(c, 306, 296, 337, 279, 362, 286);
        CGContextStrokePath(c);
    });
    const auto whitePaw = take("M203 329 Q224 307 273 304 Q299 326 294 367 Q220 408 203 359 Z");
    a["paw"] = graphic(CGRectMake(191, 293, 117, 106), 3, [&](Ctx c) {
        outline(c, "M273 304 Q225 309 209 329 C192 353 215 399 294 369 Q298 332 273 304 Z", white, 10.5);
        CGContextSaveGState(c);
        clip(c, "M271 309 C288 328 289 347 288 365 Q218 392 210 352 Q208 316 271 309 Z");
        stamp(c, whitePaw);
        CGContextRestoreGState(c);
    });
}
inline void plant(Art &a, const Raster &r) {
    auto take = [&](const char *path) {
        auto temp = r;
        return temp.slice(path);
    };
    auto front = take(
        "M0 520 L15 510 31 500 Q44 490 67 508 Q87 507 104 518 Q128 511 140 519 Q160 507 177 518 Q199 503 214 514 L223 521 235 540 231 555 0 560 Z");
    a["soil"] = graphic(CGRectMake(0, 486, 243, 74), 3, [&](Ctx c) {
        const char *edge =
            "M12 532 Q15 526 21 522 Q41 482 67 512 Q88 509 104 521 Q122 515 140 523 Q157 510 178 521 Q207 502 218 520 Q246 549 208 549 L25 549 Q4 548 12 532 Z";
        outline(c, edge, 0x6f3911, 10.7);
        CGContextSaveGState(c);
        clip(
            c,
            "M23 537 L43 510 66 522 89 522 104 530 124 525 142 532 158 523 177 530 206 520 217 540 30 540 Z");
        stamp(c, front);
        CGContextRestoreGState(c);
    });
    // G01 has a round bottom. Complete the part hidden by the mound and
    // keep the original skin, leaf design and both facial features above it.
    a["roundBase"] = graphic(CGRectMake(18, 450, 218, 118), 3, [](Ctx c) {
        outline(c, "M26 459 C26 515 72 558 125 558 C186 558 224 517 224 459 L219 457 29 457 Z", 0xfc6201,
                10.9);
    });
    auto top = take(
        "M11 461 L6 354 97 352 C130 352 158 361 185 378 Q195 386 205 398 L234 419 229 461 229 468 20 468 Z");
    a["orange"] = graphic(CGRectMake(14, 346, 222, 128), 3, [&](Ctx c) {
        const char *curve = "M26 466 L26 457 C26 402 72 359 122 359 C179 359 224 400 224 456 L224 466";
        outline(c, curve, 0xfc6201);
        CGContextSaveGState(c);
        clip(c, "M38 466 L38 451 C38 403 77 371 122 370 C175 370 212 404 212 452 L212 466 Z");
        stamp(c, top);
        CGContextRestoreGState(c);
        Mask perimeter(curve);
        stroke(c, ink, 10.9);
        CGContextAddPath(c, perimeter.path.get());
        CGContextStrokePath(c);
    });
    // The hand in the source hides the front leaf. Paint its far side under
    // the grip, then retain the original front contours and two rear leaves.
    const auto leaves = take(
        "M66 221 L182 221 205 252 213 263 Q247 244 270 275 L280 300 C222 304 191 320 197 349 L199 357 179 363 174 369 142 353 65 352 Z");
    a["leaves"] = graphic(CGRectMake(73, 225, 214, 183), 2, [&](Ctx c) {
        outline(c, "M151 334 Q162 309 200 290 L268 289 C279 315 250 341 239 346 Q216 359 198 391 L141 372 Z",
                0x409d15, 10.2);
        outline(c, "M121 336 Q127 355 122 364 L150 372 155 338 Z", 0x3f9d16, 10.5);
        stamp(c, leaves);
        stroke(c, ink, 9.9);
        CGContextMoveToPoint(c, 149.4, 335);
        CGContextAddQuadCurveToPoint(c, 142, 349, 144, 373);
        CGContextStrokePath(c);
        stroke(c, ink, 9.9);
        CGContextMoveToPoint(c, 178, 345);
        CGContextAddQuadCurveToPoint(c, 164, 359, 165, 377);
        CGContextStrokePath(c);
        // Keep the leaf broad where the original closed hand concealed it.
        outline(c, "M189 326 C205 296 243 292 265 296 Q261 319 222 337 L200 357 189 344 Z", 0x3e9d15);
    });
}
inline void head(Art &a, const Raster &r) {
    auto take = [&](const char *path) {
        auto temp = r;
        return temp.slice(path);
    };
    const auto cheeks =
        take("M237 156 L428 156 450 219 425 254 389 272 320 277 277 266 243 243 221 232 215 202 Z");
    a["rabbitHead"] = graphic(CGRectMake(192, 94, 286, 234), 2, [&](Ctx c) {
        outline(
            c,
            "M231 145 C272 103 385 93 437 152 C488 220 445 310 348 310 C260 310 203 267 207 207 Q207 178 231 145 Z",
            white, 11.6);
        stamp(c, cheeks);
    });
    a["ears"] = take("M191 0 L487 0 487 156 191 156 Z");
}
} // namespace garden
inline void Rig::makeBun(Raster &r) {
    // Preserve the two distinctive drawn mouths, the bunny's cheek marks and
    // the carrot's entire eye design. No replacement smile or human eyelid.
    art["rEyes"] = r.cut(Mask::circle(266.7, 207.3, 17.5, 24.8, 11), 0, true, true);
    art["rEyes2"] = r.cut(Mask::circle(371.2, 218.2, 17.5, 25.3, 9), 0, true, true);
    art["rCheekL"] = r.lift(Mask::circle(237.35, 228.8, 14.36, 10.56, 10.));
    art["rCheekR"] = r.lift(Mask::circle(394.6, 247.2, 15.67, 10.9, 11.));
    art["rNose"] = r.lift(Mask::circle(313.1, 217.4, 10.68, 9.8));
    art["rLip"] = r.lift(Mask("M282 225 L303 225 316 229 345 227 346 254 280 251 Z"));
    art["vEyes"] = r.lift(
        Mask("M70 444 C62 392 106 362 132 391 Q187 377 188 417 L186 461 151 461 137 456 118 450 90 454 Z"));
    art["vLip"] = r.lift(Mask("M82 449 L104 451 129 449 142 459 157 458 162 481 134 484 111 476 80 475 Z"));
    garden::ground(art);
    garden::clothes(art, r);
    garden::plant(art, r);
    garden::head(art, r);
}
} // namespace show
