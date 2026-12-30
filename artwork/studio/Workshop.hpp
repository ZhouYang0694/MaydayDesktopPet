#pragma once
#import <CoreText/CoreText.h>
#include "Characters.hpp"
namespace show::studio {
// Coordinates in the recipes use a longest side of 800. Work on the original
// samples for clean edges, then bound the backing store per painted layer.
struct Workshop {
    Art &a;
    Raster &r;
    double scale;
    Workshop(Art &art, Raster &src) : a(art), r(src), scale(std::max(src.w, src.h) / 800.) {
        a.w = int(std::round(r.w / scale));
        a.h = int(std::round(r.h / scale));
    }
    void save(std::string name, Sprite sprite) {
        if (!sprite || a.parts.count(name)) throw std::runtime_error("Empty or repeated part: " + name);
        auto &b = sprite.rect;
        b.origin.x /= scale;
        b.origin.y /= scale;
        b.size.width /= scale;
        b.size.height /= scale;
        a[name] = sprite;
    }
    void cut(const std::string &name, const Mask &mask, double collar = 0, bool fill = false) {
        auto factor = CGAffineTransformMakeScale(scale, scale);
        Mask native(CGPathCreateMutableCopyByTransformingPath(mask.path.get(), &factor));
        save(name, r.cut(native, int(std::ceil(collar * scale)), fill));
    }
    // A cut through an illustrated group may also catch disconnected specks
    // from a neighbour. Keep only islands belonging to this silhouette.
    void isolate(const std::string &name, double fraction = .018) {
        auto &part = a[name];
        Raster data(part.image.get());
        std::vector<int> label(data.pixels.size(), -1), sizes, queue;
        int maxSize = 0;
        for (int n = 0; n < data.w * data.h; n++) {
            if (label[n] >= 0 || !data.pixels[n].a) continue;
            int k = int(sizes.size());
            queue.clear();
            queue.push_back(n);
            label[n] = k;
            for (size_t j = 0; j < queue.size(); ++j) {
                int v = queue[j];
                for (int dy = -1; dy <= 1; dy++)
                    for (int dx = -1; dx <= 1; dx++) {
                        int px = v % data.w + dx, py = v / data.w + dy;
                        if (px < 0 || py < 0 || px >= data.w || py >= data.h) continue;
                        int next = py * data.w + px;
                        if (label[next] >= 0 || !data.pixels[next].a) continue;
                        label[next] = k;
                        queue.push_back(next);
                    }
            }
            sizes.push_back(int(queue.size()));
            maxSize = std::max(maxSize, sizes.back());
        }
        for (size_t i = 0; i < label.size(); i++)
            if (label[i] >= 0 && sizes[label[i]] < maxSize * fraction) data.pixels[i] = {};
        auto crop = data.sprite();
        auto b = part.rect;
        crop.rect =
            CGRectMake(b.origin.x + crop.rect.origin.x / scale, b.origin.y + crop.rect.origin.y / scale,
                       crop.rect.size.width / scale, crop.rect.size.height / scale);
        part = crop;
    }
    void discard(const char *path) {
        auto factor = CGAffineTransformMakeScale(scale, scale);
        Mask region(path);
        r.cut(Mask(CGPathCreateMutableCopyByTransformingPath(region.path.get(), &factor)));
    }
    void take(const std::string &name, const char *path, double collar = 0) { cut(name, Mask(path), collar); }
    void lift(const std::string &name, double cx, double cy, double rx, double ry, double angle = 0.) {
        cut(name, Mask::circle(cx, cy, rx, ry, angle), 0, true);
    }
    void box(const std::string &name, double x, double y, double w, double h, double radius = 0) {
        cut(name, Mask::box(x, y, w, h, radius), 0, true);
    }
    void face(int i, Point l, Point right, double rx, double ry, Point mouth = {}, double lip = 0,
              double tall = 0, double ang = 0) {
        std::string prefix = std::to_string(i);
        if (l.x > 0) lift(prefix + "l", l.x, l.y, rx, ry, ang);
        if (right.x > 0) lift(prefix + "r", right.x, right.y, rx, ry, ang);
        if (lip) lift(prefix + "s", mouth.x, mouth.y, lip, tall, ang);
    }
    void rest(const char *name = "body") { save(name, r.sprite()); }
    void notes(unsigned color = 0x3269b1) { a["note"] = cue::note(color); }
    void stars() { a["star"] = cue::star(); }
    void sweet() {
        a["heart"] = graphic(CGRectMake(-27, -25, 54, 51), 2, [](Ctx c) {
            garden::outline(
                c, "M0 22 C-5 17 -25 6 -24 -7 C-23 -22 -7 -23 0 -12 C10 -25 25 -19 24 -6 C24 4 12 14 0 22 Z",
                0xfb695f, 2.8, 0xfff3e4);
        });
    }
    void blue();
    void srrose();
    void shrimp();
    void apple();
    void balloon();
    void racer();
    void pepsi();
    void thai();
    void orbit();
    void stadium();
    void express();
    void roadster();
    void giant();
    void seats();
    void school();
    void graduation();
    void park();
    void parkseat();
    void threeguitar();
    void horizon();
    void handrose();
    void family();
    void circle();
    void backroom();
    void first();
    void loves();
    void rewind();
    void poem();
    void autobio();
    void chorus();
    void hello();
    void make(const std::string &name);
};
} // namespace show::studio
#include "parts/Garden.hpp"
#include "parts/Solo.hpp"
#include "parts/Concert.hpp"
#include "parts/Classmates.hpp"
#include "parts/Duets.hpp"
#include "parts/Albums.hpp"
#include "parts/Together.hpp"
namespace show::studio {
inline void Workshop::make(const std::string &name) {
    static const std::map<std::string, void (Workshop::*)()> recipes = {
#define DRAW(key) {#key, &Workshop::key}
        DRAW(blue),        DRAW(srrose),  DRAW(shrimp),   DRAW(apple),      DRAW(balloon), DRAW(racer),
        DRAW(pepsi),       DRAW(thai),    DRAW(orbit),    DRAW(stadium),    DRAW(express), DRAW(roadster),
        DRAW(giant),       DRAW(seats),   DRAW(school),   DRAW(graduation), DRAW(park),    DRAW(parkseat),
        DRAW(threeguitar), DRAW(horizon), DRAW(handrose), DRAW(family),     DRAW(circle),  DRAW(backroom),
        DRAW(first),       DRAW(loves),   DRAW(rewind),   DRAW(poem),       DRAW(autobio), DRAW(chorus),
        DRAW(hello)
#undef DRAW
    };
    (this->*recipes.at(name))();
}
} // namespace show::studio
