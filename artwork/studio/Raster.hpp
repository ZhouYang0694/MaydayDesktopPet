#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/ImageIO.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <queue>

namespace show {
using Ctx = CGContextRef;
inline CGColorSpaceRef colors() {
    static CGColorSpaceRef s = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    return s;
}
inline void fill(Ctx c, unsigned ink, double alpha = 1) {
    CGContextSetRGBFillColor(c, ((ink >> 16) & 255) / 255., ((ink >> 8) & 255) / 255., (ink & 255) / 255.,
                             alpha);
}
inline void stroke(Ctx c, unsigned ink, double width, double alpha = 1) {
    CGContextSetRGBStrokeColor(c, ((ink >> 16) & 255) / 255., ((ink >> 8) & 255) / 255., (ink & 255) / 255.,
                               alpha);
    CGContextSetLineWidth(c, width);
    CGContextSetLineCap(c, kCGLineCapRound);
    CGContextSetLineJoin(c, kCGLineJoinRound);
}
inline void oval(Ctx c, double x, double y, double rx, double ry, unsigned ink, double alpha = 1.) {
    fill(c, ink, alpha);
    CGContextFillEllipseInRect(c, CGRectMake(x - rx, y - ry, rx * 2, ry * 2));
}
using Bitmap = std::shared_ptr<CGImage>;
inline Bitmap owned(CGImageRef img) {
    return Bitmap(img, [](CGImageRef r) {
        if (r) CGImageRelease(r);
    });
}
struct Sprite {
    Bitmap image;
    CGRect rect = CGRectZero;
    Point center() const { return {CGRectGetMidX(rect), CGRectGetMidY(rect)}; }
    explicit operator bool() const { return image != nullptr; }
};
inline Sprite graphic(CGRect r, int resolution, std::function<void(Ctx)> draw) {
    int w = std::max(1, (int)ceil(r.size.width * resolution)),
        h = std::max(1, (int)ceil(r.size.height * resolution));
    auto c = CGBitmapContextCreate(nullptr, w, h, 8, w * 4, colors(), kCGImageAlphaPremultipliedLast);
    if (!c) return {};
    CGContextTranslateCTM(c, 0, h);
    CGContextScaleCTM(c, w / r.size.width, -h / r.size.height);
    CGContextTranslateCTM(c, -r.origin.x, -r.origin.y);
    draw(c);
    auto img = owned(CGBitmapContextCreateImage(c));
    CGContextRelease(c);
    return {img, r};
}
struct Pixel {
    unsigned char r = 0, g = 0, b = 0, a = 0;
};
static_assert(sizeof(Pixel) == 4);
// Geometry is specified once in source pixels, with the origin at top left.
// A cut is an articulated part of a drawing, never an animation frame.
struct Mask {
    std::shared_ptr<CGPath> path;
    explicit Mask(CGMutablePathRef p) : path(p, [](CGPathRef q) { CGPathRelease(q); }) {}
    explicit Mask(const char *str) : Mask(CGPathCreateMutable()) {
        auto p = path.get();
        char cmd = 'M';
        auto number = [&]() {
            char *end = nullptr;
            double d = strtod(str, &end);
            if (end <= str) {
                fprintf(stderr, "Mask syntax at %s\n", str);
                abort();
            };
            str = end;
            return d;
        };
        while (*str) {
            if (*str == ' ' || *str == '\n' || *str == '\t') {
                str++;
                continue;
            }
            if (*str >= 'A' && *str <= 'Z') cmd = *str++;
            if (cmd == 'Z') {
                CGPathCloseSubpath(p);
                cmd = 'M';
                continue;
            }
            double x = number(), y = number();
            if (cmd == 'M') {
                CGPathMoveToPoint(p, nullptr, x, y);
                cmd = 'L';
            } else if (cmd == 'L')
                CGPathAddLineToPoint(p, nullptr, x, y);
            else if (cmd == 'Q') {
                double u = number(), v = number();
                CGPathAddQuadCurveToPoint(p, nullptr, x, y, u, v);
            } else if (cmd == 'C') {
                double a = number(), b = number(), u = number(), v = number();
                CGPathAddCurveToPoint(p, nullptr, x, y, a, b, u, v);
            } else
                abort();
        }
    }
    static Mask circle(double x, double y, double rx, double ry, double angle = 0) {
        Mask s(CGPathCreateMutable());
        CGAffineTransform t = CGAffineTransformMakeTranslation(x, y);
        t = CGAffineTransformRotate(t, rad(angle));
        CGPathAddEllipseInRect(s.path.get(), &t, CGRectMake(-rx, -ry, 2 * rx, 2 * ry));
        return s;
    }
    static Mask box(double x, double y, double w, double h, double radius = 0) {
        Mask s(CGPathCreateMutable());
        CGPathAddRoundedRect(s.path.get(), nullptr, CGRectMake(x, y, w, h), radius, radius);
        return s;
    }
};
struct Raster {
    int w = 0, h = 0;
    std::vector<Pixel> pixels;
    explicit Raster(CGImageRef image) {
        if (!image) return;
        w = (int)CGImageGetWidth(image);
        h = (int)CGImageGetHeight(image);
        pixels.resize(w * h);
        auto c =
            CGBitmapContextCreate(pixels.data(), w, h, 8, w * 4, colors(), kCGImageAlphaPremultipliedLast);
        CGContextDrawImage(c, CGRectMake(0, 0, w, h), image);
        CGContextRelease(c);
    }
    Raster(int width, int height) : w(width), h(height), pixels(width * height) {}
    Pixel &at(int x, int y) { return pixels[x + y * w]; }
    Sprite sprite(int xoff = 0, int yoff = 0) const {
        int x0 = w, x1 = 0, y0 = h, y1 = 0;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                if (pixels[y * w + x].a > 0) {
                    x0 = std::min(x, x0);
                    y0 = std::min(y, y0);
                    x1 = std::max(x, x1);
                    y1 = std::max(y, y1);
                }
        if (x0 > x1 || y0 > y1) return {};
        int ww = x1 - x0 + 1, hh = y1 - y0 + 1;
        // One transparent texel around every crop prevents edge extrusion on rotation.
        auto c = CGBitmapContextCreate(nullptr, ww + 2, hh + 2, 8, (ww + 2) * 4, colors(),
                                       kCGImageAlphaPremultipliedLast);
        if (!c) return {};
        auto dst = (Pixel *)CGBitmapContextGetData(c);
        for (int y = 0; y < hh; y++)
            memcpy(dst + (y + 1) * (ww + 2) + 1, pixels.data() + (y0 + y) * w + x0, ww * 4);
        auto img = owned(CGBitmapContextCreateImage(c));
        CGContextRelease(c);
        return {img, CGRectMake(xoff + x0 - 1, yoff + y0 - 1, ww + 2, hh + 2)};
    }
    // Small islands such as pupils or lips move over a continuous patch of skin.
    // For articulated arms and heads only a narrow band under the joint is needed.
    Sprite cut(const Mask &shape, int collar = 0, bool facial = false, bool skin = false) {
        CGRect box = CGPathGetPathBoundingBox(shape.path.get());
        int x0 = std::max(0, (int)floor(CGRectGetMinX(box)) - 2),
            y0 = std::max(0, (int)floor(CGRectGetMinY(box)) - 2);
        int width = std::min(w, (int)ceil(CGRectGetMaxX(box)) + 2) - x0;
        int height = std::min(h, (int)ceil(CGRectGetMaxY(box)) + 2) - y0;
        if (width < 1 || height < 1) return {};
        Raster decal(width, height);
        std::vector<uint8_t> mask(width * height);
        auto mc = CGBitmapContextCreate(mask.data(), width, height, 8, width, nullptr, kCGImageAlphaOnly);
        CGContextTranslateCTM(mc, -x0, y0 + height);
        CGContextScaleCTM(mc, 1., -1.);
        CGContextSetGrayFillColor(mc, 1., 1.);
        CGContextAddPath(mc, shape.path.get());
        CGContextFillPath(mc);
        CGContextRelease(mc);
        std::vector<int> dist(width * height, -1), queue;
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++) {
                int i = y * width + x;
                Pixel &v = at(x0 + x, y0 + y);
                if (mask[i] < 120) {
                    if (v.a > 205 && (!skin || (v.r > 145 && v.g > 79))) dist[i] = 0;
                    continue;
                }
                decal.pixels[i] = v;
                v = {};
            }
        if (collar || facial) {
            const int step[] = {1, -1, width, -width};
            auto neighbors = [&](int i, auto fn) {
                int x = i % width, y = i / width;
                for (int d : step)
                    if (!((!x && d == -1) || (x + 1 == width && d == 1) || (!y && d == -width) ||
                          (y + 1 == height && d == width)))
                        fn(i + d);
            };
            for (int i = 0; i < width * height; i++)
                if (decal.pixels[i].a > 24) {
                    bool adjacent = false;
                    neighbors(i, [&](int j) {
                        if (dist[j] == 0) adjacent = true;
                    });
                    if (adjacent) {
                        dist[i] = 1;
                        queue.push_back(i);
                    }
                }
            auto local = [&](int k) -> Pixel & { return at(x0 + k % width, y0 + k / width); };
            for (size_t k = 0; k < queue.size(); ++k) {
                int i = queue[k], d = dist[i], r = 0, g = 0, b = 0, n = 0;
                neighbors(i, [&](int j) {
                    if (dist[j] >= 0 && dist[j] < d) {
                        auto v = local(j);
                        r += v.r;
                        g += v.g;
                        b += v.b;
                        ++n;
                    }
                    if ((d < collar || facial) && dist[j] < 0 && decal.pixels[j].a > 24) {
                        dist[j] = d + 1;
                        queue.push_back(j);
                    }
                });
                if (n) local(i) = {(uint8_t)(r / n), (uint8_t)(g / n), (uint8_t)(b / n), 255};
            }
            // Harmonic colour extension over small feature masks prevents hard rims.
            if (facial && !queue.empty()) {
                struct RGB {
                    float r, g, b;
                };
                std::vector<RGB> temp(width * height);
                for (int i = 0; i < width * height; i++) {
                    Pixel v = local(i);
                    temp[i] = {(float)v.r, (float)v.g, (float)v.b};
                }
                int iterations = std::clamp(dist[queue.back()] * 2, 12, 68);
                for (int pass = 0; pass < iterations; pass++)
                    for (int i : queue) {
                        float r = 0, g = 0, b = 0, n = 0;
                        neighbors(i, [&](int j) {
                            if (dist[j] >= 0) {
                                auto c = temp[j];
                                r += c.r;
                                g += c.g;
                                b += c.b;
                                n += 1.f;
                            }
                        });
                        if (n > 0) {
                            auto &c = temp[i];
                            float relax = 1.54f;
                            c.r += relax * (r / n - c.r);
                            c.g += relax * (g / n - c.g);
                            c.b += relax * (b / n - c.b);
                        }
                    }
                auto channel = [](float a) { return (uint8_t)std::clamp((int)roundf(a), 0, 255); };
                for (int i : queue) {
                    auto c = temp[i];
                    local(i) = {channel(c.r), channel(c.g), channel(c.b), 255};
                }
            }
        }
        return decal.sprite(x0, y0);
    }
    Sprite lift(const Mask &m) { return cut(m, 0, true); }
    Sprite slice(const char *path, int overlap = 0) { return cut(Mask(path), overlap); }
};
} // namespace show
