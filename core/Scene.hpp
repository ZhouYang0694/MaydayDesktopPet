#pragma once
#include "scenes/Actor.hpp"
#include "scenes/Performance.hpp"
namespace show {
class Scene {
    Pick pick;
    std::vector<Actor> cast;
    std::shared_ptr<const Rig> drawing;
    const stage::Script *script = nullptr;
    stage::Motion motion;
    Score frame;
    std::map<const Texture *, std::shared_ptr<void>> pictures;
    bool stand;
    int faceMask = 0;
    double crop = 0;
    double w = 0, h = 0, size = 0;
    void prepare(Library &lib) {
        const auto &key = pick.card().key;
        auto it = stage::scripts().find(key);
        if (it != stage::scripts().end()) {
            script = &it->second;
            drawing = lib.get(key);
            if ((key == "hello" || key == "rewind") && pick.count() < 5)
                crop = (800 - std::min(800., 160. * pick.count() + 66.)) * .5;
            w = drawing->art.w + 2 * script->side - 2 * crop;
            h = drawing->art.h + script->top + script->bottom;
            size = script->size;
            motion.lengthSec = script->duration;
            return;
        }
        if (key == "pink" || key == "future") {
            const char *young[] = {"F02", "F03", "F04", "F05", "F06"},
                       *elder[] = {"F08", "F09", "F10", "F11", "F12"};
            double left = 18;
            cast.reserve(5);
            for (int i : colorOrder)
                if (pick.contains(i)) {
                    auto &a = cast.emplace_back(lib.get(key == "future" ? elder[i] : young[i]), i);
                    double scale = std::min(1., 376. / a.art->art.h);
                    a.at(left, 406. - scale * a.art->art.h, scale);
                    left += a.width() + 14;
                }
            w = left + 4;
            h = 419;
            size = 119;
            return;
        }
        struct Fixed {
            const char *id;
            double top, side, height;
        };
        static const std::map<std::string, Fixed> fixed = {
            {"golden", {"F13", .08, .055, 124}},  {"bunny", {"G03", .158, .096, 177}},
            {"carrot", {"G01", .111, .135, 146}}, {"karaoke", {"G02", .16, .23, 156}},
            {"heroes", {"E07", .12, .082, 155}},  {"signs", {"H04", .215, .075, 174}}};
        auto f = fixed.at(key);
        auto &a = cast.emplace_back(lib.get(f.id), 0);
        a.at(f.side * a.width(), f.top * a.height(), 1.);
        w = a.width() * (1. + 2 * f.side);
        h = a.height() * (1.043 + f.top);
        size = f.height;
    }
    int closest(Point p) const {
        int result = 0;
        auto distance = [&](const Actor &a) { return std::abs(p.x - a.origin.x - a.width() * .5); };
        for (int i = 1; i < int(cast.size()); ++i)
            if (distance(cast[i]) < distance(cast[result])) result = i;
        return result;
    }
    void pose() {
        frame.clear();
        if (script) {
            const auto &art = drawing->art;
            auto root = shift(script->side - crop, script->top);
            // Hang below the grab point while the mouse is down, without a spring on release.
            root = root * joint(art.w * .5, art.h * .18, -motion.aim.x * 2.1 * motion.drag) *
                   sizeAt(art.w * .5, art.h * .54, 1. - .009 * motion.drag + .006 * motion.press,
                          1. + .009 * motion.drag - .009 * motion.press);
            stage::Pose actor({art, frame, root}, pick, motion, stand);
            (actor.*script->play)();
        } else
            for (auto &a : cast)
                a.art->perform(a.m, {a.art->art, frame, a.axis()});
    }

  public:
    Scene(Library &library, Pick p, bool shelf = false) : pick(std::move(p)), stand(shelf) {
        pick.normalize();
        prepare(library);
        frame.reserve(script ? 40 : cast.size() * 12);
        pose();
        if (frame.empty()) throw std::runtime_error("Empty performance");
        // Only textures present in this cast are decoded. The first pose
        // includes the invisible props used by subsequent gestures.
        for (const auto &layer : frame) {
            if (script && layer.name.size() == 2 && layer.name[0] >= '0' && layer.name[0] <= '4' &&
                (layer.name[1] == 'l' || layer.name[1] == 'r'))
                faceMask |= 1 << (layer.name[0] - '0');
            auto *tex = layer.sprite.image.get();
            if (!pictures.count(tex)) pictures.emplace(tex, library.resolve(*tex));
        }
    }
    void *pixels(const Sprite &s) const { return pictures.at(s.image.get()).get(); }
    double width() const { return w; }
    double height() const { return h; }
    double desiredHeight() const { return size; }
    double aspect() const { return w / h; }
    const Score &layers() const { return frame; }
    const Pick &selection() const { return pick; }
    double age() const { return script ? motion.age : cast.front().m.action; }
    int count() const { return script ? (pick.selectable() ? pick.count() : 1) : int(cast.size()); }
    bool contains(Point p, double margin = 0.) const {
        if (p.x < 0 || p.x >= w || p.y < 0 || p.y >= h) return false;
        for (auto it = frame.rbegin(); it != frame.rend(); ++it)
            if (hit(*it, p, margin)) return true;
        return false;
    }
    void tap(Point point, bool quiet = false) {
        if (quiet) return;
        if (script) {
            motion.tap(point - Point{script->side - crop, script->top}, pick.card().key == "stadium");
            return;
        }
        int lead = closest(point);
        for (int i = 0; i < int(cast.size()); ++i) {
            auto &a = cast[i];
            auto p = a.local(point);
            if (i == lead)
                a.m.release(p);
            else {
                a.delay = stagger(lead, i);
                a.pending = p;
            }
        }
    }
    bool advance(double dt, Command input = {}) {
        dt = std::clamp(dt, 0., .085);
        bool lively = false;
        if (script) {
            lively = motion.tick(dt, input, {w * .5, h * .47}, pick.card().key == "stadium") ||
                     motion.blinking(faceMask);
        } else {
            int nearest = closest(input.mouse);
            for (int i = 0; i < int(cast.size()); ++i) {
                auto c = input;
                if (i != nearest && !input.drag) c.held = false;
                lively = cast[i].tick(dt, c) || lively;
            }
        }
        pose();
        return lively;
    }
};
} // namespace show
