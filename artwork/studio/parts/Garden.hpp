#pragma once
namespace show::studio {
inline void Workshop::blue() {
    // Separate stems, the matte skin, eye whites, pupils, brows and mouth.
    // The sheet doesn't need a background, lettering or cast shadow.
    a.w = 644;
    a.h = 800;
    a["west"] = graphic(CGRectMake(104, 12, 239, 263), 2, [](Ctx c) {
        garden::outline(
            c,
            "M294 271 L279 230 C212 259 206 212 175 224 C123 245 103 221 119 178 C127 153 95 142 112 100 C121 77 156 81 163 62 C179 19 224 43 243 63 C278 88 249 120 272 142 C302 166 307 186 293 219 L313 266 Z",
            0x142139);
    });
    a["mid"] = graphic(CGRectMake(139, 0, 266, 273), 2, [](Ctx c) {
        garden::outline(
            c,
            "M303 260 L298 233 Q275 245 260 212 C245 190 205 211 182 187 C160 165 184 147 165 125 C121 81 167 50 178 31 C205 -9 246 11 268 24 C304 43 351 16 363 67 C384 104 352 142 365 172 Q380 223 319 232 L321 265 Z",
            0x0d162a);
        cue::pen(c, "M267 58 C234 88 297 92 283 133 C275 155 308 152 306 205", 9, 0x1a2b49);
    });
    a["east"] = graphic(CGRectMake(291, -3, 239, 285), 2, [](Ctx c) {
        garden::outline(
            c,
            "M325 263 L335 235 C306 227 315 194 325 169 Q334 148 310 122 C277 80 344 70 362 42 C391 -11 457 -17 465 42 C470 70 534 58 515 118 C509 143 476 149 491 183 C505 228 443 256 399 242 L364 247 350 273 Z",
            0x14233e);
        cue::pen(c, "M415 60 C446 98 386 101 411 142 C433 174 378 170 382 206", 10, 0x0c1629);
    });
    a["shell"] = graphic(CGRectMake(23, 239, 599, 555), 1, [](Ctx c) {
        garden::outline(
            c,
            "M320 246 C487 246 604 359 613 527 C626 704 502 788 320 788 C138 788 29 699 29 539 C29 372 153 246 320 246 Z",
            0x263f79);
        garden::outline(
            c,
            "M554 362 C593 409 611 478 613 527 C626 704 502 788 320 788 Q196 788 119 732 C316 792 575 695 580 482 Q579 409 554 362 Z",
            0x1c3264);
    });
    for (int i = 0; i < 2; i++) {
        double u = i ? 376 : 271, v = i ? 508 : 516;
        a[i ? "right" : "left"] = graphic(CGRectMake(u - 50, v - 62, 100, 124), 2, [=](Ctx c) {
            CGContextTranslateCTM(c, u, v);
            CGContextRotateCTM(c, rad(i ? -7 : 6));
            oval(c, 0, 0, 48, 59, 0xfffefd);
        });
        a[i ? "irisR" : "irisL"] = graphic(CGRectMake(u - 42, v - 53, 84, 106), 2, [=](Ctx c) {
            oval(c, u + (i ? -5 : 5), v - 1, 34.5, 48, 0x4974a9);
        });
    }
    a["browL"] = graphic(CGRectMake(214, 402, 111, 54), 3,
                         [](Ctx c) { cue::pen(c, "M224 429 L304 444 294 414", 12, 0x100f13); });
    a["browR"] = graphic(CGRectMake(331, 404, 104, 53), 3,
                         [](Ctx c) { cue::pen(c, "M345 415 L337 444 422 421", 12, 0x100f13); });
    a["lip"] = graphic(CGRectMake(237, 548, 176, 57), 2, [](Ctx c) {
        cue::pen(c, "M251 565 C258 610 302 574 325 577 C350 573 382 609 397 557", 14, 0x100f13);
    });
    a["echo"] = cue::echo(0xa4d4ff, 0x17284c);
}
inline void Workshop::srrose() {
    lift("irisL", 334, 370, 50, 69, 16);
    lift("irisR", 436, 386, 49, 69, 8);
    a["mouth"] = graphic(CGRectMake(330, 449, 80, 75), 2,
                         [](Ctx c) { cue::pen(c, "M346 469 C332 517 393 518 394 474", 20, 0x241616); });
    // Complete the bud behind both leaves, so the petals remain closed
    // even when the leaves fold up over the eyes.
    a["body"] = graphic(CGRectMake(148, 35, 506, 618), 1, [](Ctx c) {
        garden::outline(
            c,
            "M224 154 C248 93 282 103 311 104 C377 22 489 63 525 132 C657 112 655 212 599 251 C553 323 593 458 517 561 Q472 640 357 618 C176 583 176 473 201 371 Q222 291 184 239 C154 193 189 152 224 154 Z",
            0xd8181c, 19, 0x241616);
        garden::outline(c, "M339 187 Q421 106 518 131 Q552 151 555 189 L440 229 Z", 0x961016);
        cue::pen(
            c,
            "M231 150 C208 210 397 257 500 264 Q561 269 598 251 M310 104 C269 174 410 220 456 222 M363 247 Q521 215 563 184 M523 129 Q556 165 551 191",
            17, 0x241616);
        oval(c, 323, 368, 64, 84, 0xfffefe);
        oval(c, 445, 386, 62, 85, 0xfffefe);
    });
    a["stem"] = graphic(CGRectMake(293, 552, 136, 224), 1, [](Ctx c) {
        garden::outline(c, "M327 597 L407 606 392 731 C388 767 309 759 314 719 Z", 0x419919, 19, 0x241616);
    });
    a["left"] = graphic(CGRectMake(119, 400, 252, 268), 1, [](Ctx c) {
        garden::outline(
            c,
            "M346 625 Q346 556 281 516 C260 362 113 407 151 532 C171 604 284 649 333 641 Q349 639 346 625 Z",
            0x409e17, 19, 0x241616);
    });
    a["right"] = graphic(CGRectMake(346, 456, 263, 225), 1, [](Ctx c) {
        garden::outline(
            c,
            "M368 625 Q381 571 431 549 C503 422 635 482 575 577 C536 639 407 670 376 651 Q361 644 368 625 Z",
            0x429d1a, 19, 0x241616);
    });
    sweet();
}
inline void Workshop::shrimp() {
    lift("irisL", 182, 238, 31, 46);
    lift("irisR", 254, 239, 31, 45);
    lift("mouth", 218, 305, 33, 21);
    take("tail", "M381 49 L494 12 550 4 659 24 649 168 L613 181 Q561 179 505 238 L384 230 380 166 381 128 Z",
         13);
    a["joint"] = graphic(CGRectMake(484, 156, 124, 101), 2, [](Ctx c) {
        oval(c, 552, 198, 53, 35, 0x241415);
        oval(c, 549, 194, 48, 29, 0xfe4121);
    });
    rest();
    a["bubble"] = graphic(CGRectMake(-23, -23, 46, 46), 2, [](Ctx c) {
        oval(c, 0, 0, 20, 20, 0xb6e5fc, .63);
        stroke(c, 0x325073, 2.6);
        CGContextStrokeEllipseInRect(c, CGRectMake(-20, -20, 40, 40));
        cue::pen(c, "M-13 -3 Q-11 -11 -4 -13", 4, 0xffffff);
    });
}
} // namespace show::studio
