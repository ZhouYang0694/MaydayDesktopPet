#pragma once
namespace show::stage {
inline void Pose::chorus() const {
    double huddle = beat(.09, .76, 1.77, .98), sing = beat(.42, .39, 1.97, .65);
    double sway = wave(.62 * t) * huddle, answer = sing * wave(1.22 * t - .11);
    auto body = breathe(386, 395) * joint(397, 382, 1.77 * sway);
    auto mic = body * joint(398, 373, 1.83 * sway);
    auto left = body * turn({202, 178}, 5 * huddle + x, 4.8 * huddle, 1.9 * answer);
    auto host = body * turn({392, 155}, .83 * x - 3.3 * sway, 2.62 * sway, -1.3 * b + 2 * answer);
    auto right = body * turn({593, 176}, -6 * huddle + x, -4.2 * huddle, -2 * answer);
    put("body", body);
    put("pole", mic);
    put("left", left);
    put("right", right);
    put("host", host);
    for (int i = 0; i < 5; i++) {
        double delay = .14 * std::abs(i - 2);
        face(i,
             i == 0   ? left
             : i == 4 ? right
             : i == 2 ? host
                      : body,
             beat(.79 + delay, .14, .19, .22), sing * syllable(t - delay), .68, (i - 2) * 11.);
    }
    put("mic", mic);
    note(host, {301, 49}, .27, -42, -54, .52);
    note(host, {454, 40}, .98, 51, -54, .46);
    note(left, {134, 144}, 1.77, -42, -89, .53);
    note(right, {675, 173}, 2.31, 40, -106, .58);
}
inline void Pose::hello() const {
    constexpr int order[] = {Stone, Monster, Ashin, Masa, Ming};
    constexpr double centers[] = {86, 239, 401, 566, 721};
    constexpr Point shoulder[] = {{66, 190}, {214, 189}, {370, 191}, {598, 196}, {753, 203}};
    constexpr double reach[] = {4.5, 15., 18., -7., 5.};
    int k = 0;
    for (int i = 0; i < 5; i++) {
        if (!pick.contains(order[i])) continue;
        auto suffix = std::to_string(i);
        double mid = pick.count() == 5 ? centers[i] : 400 + (k++ - (pick.count() - 1) * .5) * 160;
        double delay = .04 + .00091 * std::abs(mid - m.focus.x);
        double greet = beat(delay, .32, 1.74, .71), nod = beat(delay + .34, .31, .12, .52);
        double swing = greet * wave(1.67 * t + i * .06);
        auto body = shift(mid - centers[i], 0) * breathe(310, centers[i]) *
                    joint(centers[i], 310, .42 * x + 1.42 * swing + (i > 2 ? -1. : 1.) * nod);
        put("p" + suffix, body);
        face(i, body, beat(.88 + delay, .13, .049, .156), nod * .51, .61);
        auto arm = body * about(shoulder[i], spin(reach[i] * swing + ((i == 1 || i == 2) ? 6 * greet : 0)));
        put("arm" + suffix, arm);
        if (i == 3) {
            put("hat", body * turn({568, 84}, -4.1 * nod, -2.16 * nod, -5.6 * nod));
            sparkle(body, {613, 63}, delay + .59, .42);
        }
    }
}
} // namespace show::stage
