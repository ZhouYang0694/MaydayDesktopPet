#pragma once
namespace show {
// Matte response is baked once into the articulated surfaces, never into the
// supplied art. Compress narrow specular peaks, retain the large soft shadows.
inline void prepareMaterial(Raster &r, M m) {
    if (orb(m) && m != M::F13) {
        // A broad sky gradient and a diffuse underside, with no specular
        // highlight. The centre stays colourfast as the face rotates.
        for (int y = 0; y < r.h; ++y)
            for (int x = 0; x < r.w; ++x) {
                auto &p = r.at(x, y);
                if (!p.a) continue;
                double u = (x + .5) * 2. / r.w - 1., v = (y + .5) * 2. / r.h - 1.;
                double radius = sat(u * u + v * v);
                double sky = .145 * ease((-.22 * u - .97 * v - .12) / .84) * (1. - .45 * radius * radius);
                double dark =
                    .154 * ease((.28 * u + .90 * v + .62 * radius - .18) / 1.36) + .034 * radius * radius;
                double strength = sat((std::max({p.r, p.g, p.b}) - std::min({p.r, p.g, p.b})) * 2.2 / p.a);
                auto diffuse = [&](double c, double attenuation, double warmth) {
                    double soft = mix(c, p.a * warmth, sky) * (1. - attenuation * dark);
                    return uint8_t(std::clamp(round(mix(c, soft, strength)), 0., double(p.a)));
                };
                p = {diffuse(p.r, .86, 1.), diffuse(p.g, 1.21, .965), diffuse(p.b, .89, .985), p.a};
            }
        return;
    }
    if (m == M::Bun) {
        for (auto &p : r.pixels)
            if (p.a) {
                const double k = double(p.a) / 255.;
                if (p.r < 120. * k && p.g < 78. * k && p.b < 47. * k && p.r > p.g * 1.29) {
                    const double amount = sat((132 - p.r / k) / 55.);
                    p.r = uint8_t(mix(p.r, 27 * k, amount));
                    p.g = uint8_t(mix(p.g, 20 * k, amount));
                    p.b = uint8_t(mix(p.b, 17 * k, amount));
                }
            }
        return;
    }
}
} // namespace show
