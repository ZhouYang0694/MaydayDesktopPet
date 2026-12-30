#pragma once
namespace show::studio {
inline void Workshop::stadium() {
    // The four keys live behind the band. Separate their silhouettes at the
    // actual hairlines so a letter can be depressed without moving a head.
    discard(
        "M0 -10 L810 -10 810 174 704 176 687 163 Q680 117 646 111 Q609 108 595 159 L586 169 561 168 Q568 148 555 125 Q544 107 522 114 Q492 112 485 166 L441 166 443 144 Q443 126 420 115 Q407 99 384 104 L388 109 Q358 108 351 134 L357 134 351 157 348 160 Q346 132 338 147 L339 161 333 167 308 166 Q307 122 277 119 Q257 105 227 132 L217 147 224 144 216 166 193 163 186 170 Q175 107 138 122 Q113 130 104 171 L0 170 Z");
    face(0, {128, 154}, {155, 164}, 5.8, 5.6, {134, 174}, 8, 3.7, 16);
    face(1, {246, 171}, {277, 165}, 5.4, 5.4, {262, 183}, 9.4, 3.8, -9);
    face(2, {376, 158}, {406, 157}, 5, 5, {392, 173}, 6.9, 8);
    face(3, {}, {524, 159}, 6, 6, {505, 176}, 5.8, 9);
    face(4, {649, 163}, {673, 158}, 4.1, 4.2, {659, 174}, 7.8, 3, -9);
    discard(
        "M313 156 L336 156 335 164 326 172 309 172 Z M351 158 L357 159 359 166 352 168 Z M443 156 L485 158 483 171 442 170 Z M564 156 L593 157 597 172 555 172 Z M690 142 L727 131 736 173 690 173 Z");
    take("point", "M322 140 L349 136 350 160 360 169 350 187 350 199 358 205 351 224 330 216 Z", 5);
    take("mic", "M400 278 L414 254 432 253 428 286 411 304 402 318 389 315 392 300 Z", 9);
    take("kick", "M591 313 L637 317 639 364 623 379 598 370 Z", 6);
    take("vocal",
         "M317 65 L449 65 462 209 450 281 483 377 472 396 304 396 297 332 332 259 332 215 325 182 Z");
    take("bass", "M13 76 L189 80 188 197 208 216 206 242 174 260 186 396 11 396 Z");
    take("red", "M186 83 L320 74 325 202 322 273 299 314 303 397 179 397 Z");
    take("white", "M451 75 L580 65 587 170 607 183 612 231 573 284 573 396 477 397 452 326 Z");
    rest("drummer");
    for (auto name : {"vocal", "red", "white", "bass", "drummer", "point"})
        isolate(name);
    for (int on = 0; on < 2; on++) {
        a[on ? "gold" : "ivory"] = graphic(CGRectMake(-89, -85, 178, 170), 2, [=](Ctx c) {
            for (int j = 0; j < 3; j++) {
                double k = j == 0 ? 0 : j == 1 ? 4 : 10;
                Mask panel = Mask::box(-87 + k, -81 + k, 174 - 2 * k, 162 - 2 * k, 29 - 1.35 * j);
                fill(c, on ? (j == 0   ? 0x7b3714
                              : j == 1 ? 0xf68c34
                                       : 0xffa451)
                           : (j == 0   ? 0x665786
                              : j == 1 ? 0xe2dcf0
                                       : 0xf3f0fc));
                CGContextAddPath(c, panel.path.get());
                CGContextFillPath(c);
            }
        });
    }
    constexpr unsigned ink = 0x0935ec;
    for (char l : std::string("LOVE")) {
        a[std::string(1, l)] = graphic(CGRectMake(-70, -67, 140, 134), 2, [=](Ctx c) {
            if (l == 'L') cue::pen(c, "M-22 -40 Q-27 5 -23 27 Q-22 45 31 37", 43, ink);
            if (l == 'O') {
                stroke(c, ink, 39);
                CGContextStrokeEllipseInRect(c, CGRectMake(-38, -40, 76, 80));
            }
            if (l == 'V') cue::pen(c, "M-41 -39 L-9 36 Q-2 46 8 35 L40 -39", 41, ink);
            if (l == 'E') {
                cue::pen(c, "M35 -42 L-23 -42 Q-35 -42 -35 -31 L-35 31 Q-35 41 -25 41 L37 41", 34, ink);
                cue::pen(c, "M-34 0 L28 0", 28, ink);
            }
        });
    }
    sweet();
}
inline void Workshop::express() {
    cut("rail", Mask::box(42, 167, 712, 7), 7);
    cut("wheel0", Mask::circle(144, 365, 35.7, 35.7));
    cut("wheel1", Mask::circle(219, 365, 35.7, 35.7));
    cut("wheel2", Mask::circle(624, 365, 35.7, 35.7));
    take("pink", "M685 43 L774 41 773 120 722 120 696 97 Z");
    discard("M718 107 L731 126 717 174 709 174 Z");
    take("wand", "M464 8 L499 8 495 47 509 87 493 103 463 74 Z", 7);
    take("stick", "M413 107 L443 85 445 103 418 129 409 123 Z", 4);
    take("white", "M18 11 L180 6 193 189 50 189 52 166 Z");
    take("bass", "M196 36 L332 35 329 112 299 130 297 189 196 189 Z");
    take("drums", "M305 24 L455 18 474 120 462 189 301 189 304 133 351 107 Z");
    take("singer", "M464 15 L580 17 586 189 466 189 Z");
    take("lead", "M586 17 L708 22 711 138 689 189 586 189 Z");
    for (auto name : {"white", "bass", "singer", "lead", "drums"})
        isolate(name, .009);
    discard("M0 0 L800 0 800 165 0 165 Z");
    rest("coach");
    a["tether"] = graphic(CGRectMake(701, 92, 36, 84), 2,
                          [](Ctx c) { cue::pen(c, "M713 171 L728 104", 2.4, 0x221b25); });
    a["rail"] = graphic(CGRectMake(41, 163, 714, 13), 2, [](Ctx c) {
        cue::pen(c, "M48 173 Q49 171 54 171 L740 171 Q746 171 746 173", 6.8, 0x181921);
        cue::pen(c, "M48 173 Q49 171 54 171 L740 171 Q746 171 746 173", 3.5, 0xb5b6bd);
    });
    a["window"] = graphic(CGRectMake(-12, -7, 24, 14), 2, [](Ctx c) {
        for (int i = 0; i < 3; i++) {
            fill(c, 0xfff0ac);
            CGContextFillRect(c, CGRectMake(i * 7 - 10, -5, 5, 4));
            CGContextFillRect(c, CGRectMake(i * 7 - 10, 2, 5, 4));
        }
    });
    notes(0xff9554);
}
inline void Workshop::roadster() {
    face(0, {111, 180}, {153, 168}, 7.8, 8, {135, 192}, 11, 4, -16);
    face(1, {252, 171}, {296, 163}, 8, 8, {279, 187}, 10, 4, -10);
    face(2, {372, 107}, {412, 103}, 7.6, 7.6);
    face(3, {508, 191}, {550, 191}, 7, 7, {531, 216}, 10, 4);
    face(4, {629, 169}, {670, 158}, 7.2, 7.2, {657, 178}, 9, 4, -12);
    take("mic", "M342 203 L381 127 Q403 112 412 142 L403 190 386 218 353 225 Z", 12);
    take("singer", "M310 -2 L478 -2 480 144 453 222 454 266 357 267 350 223 331 190 331 143 313 115 Z", 11);
    take("cymbal", "M271 239 Q324 208 387 238 Q340 260 273 248 Z", 6);
    take("windshield",
         "M46 354 L116 351 136 371 Q180 347 321 352 L520 352 Q645 350 662 377 L759 369 749 618 54 618 Z", 7);
    rest("band");
    a["beam"] = graphic(CGRectMake(-58, -21, 116, 42), 2, [](Ctx c) {
        auto mask = Mask::box(-54, -18, 108, 36, 10);
        fill(c, 0xffefa6, .9);
        CGContextAddPath(c, mask.path.get());
        CGContextFillPath(c);
        oval(c, 0, 0, 42, 12, 0xfffee8, .96);
    });
    notes(0x2269b6);
}
inline void Workshop::giant() {
    take("head", "M590 39 L752 -12 803 4 805 132 689 119 660 96 Q642 84 646 62 Z", 10);
    take("neck", "M407 283 L517 143 643 47 727 102 526 287 485 349 Q463 339 407 283 Z", 8);
    take("tail", "M-5 333 L142 295 155 323 136 390 3 430 Z", 6);
    take("foot0", "M126 395 L148 374 214 380 190 475 96 471 Z", 9);
    take("foot1", "M240 385 Q261 376 299 400 L318 465 225 466 Z", 5);
    take("foot2", "M347 373 Q387 371 419 387 L423 472 315 475 Z", 6);
    take("foot3", "M469 409 Q476 355 540 371 L593 470 477 471 Z", 3);
    a["joint"] = graphic(CGRectMake(-37, -27, 74, 54), 2, [](Ctx c) {
        oval(c, 0, 0, 34, 25, 0x201c22);
        oval(c, 0, 0, 31, 22, 0x596783);
    });
    take(
        "guard",
        "M113 158 L147 168 252 166 331 163 352 151 369 160 477 158 492 145 510 161 492 225 425 274 222 285 119 282 Z",
        0);
    discard("M121 167 L495 158 492 226 125 227 Z");
    face(0, {193, 93}, {226, 88}, 4.7, 4.7);
    face(1, {295, 78}, {329, 76}, 5, 5);
    face(2, {409, 70}, {437, 66}, 5.4, 6);
    take("lead", "M107 0 L254 0 262 82 261 171 115 171 Z");
    take("vocal", "M252 -5 L355 -4 365 153 355 163 262 169 Z");
    take("gold", "M354 -4 L535 0 529 153 366 164 Z");
    for (auto name : {"lead", "vocal", "gold"})
        isolate(name);
    rest("body");
    a["bulb"] = graphic(CGRectMake(-5, -5, 10, 10), 2, [](Ctx c) {
        oval(c, 0, 0, 4.5, 4.5, 0xffde86);
        oval(c, 0, 0, 2.4, 2.4, 0xfffffe);
    });
    notes(0x92521e);
}
} // namespace show::studio
