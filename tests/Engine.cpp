#include "../core/Scene.hpp"
#include "../core/State.hpp"
#include "../core/Search.hpp"
#include <iostream>
#include <set>
#include <unordered_map>
using namespace show;

static std::shared_ptr<void> png(const uint8_t *data, size_t n) {
    assert(n > 24 && data[0] == 137 && data[1] == 'P' && data[2] == 'N' && data[3] == 'G');
    return std::make_shared<int>(0);
}
static std::unordered_map<const Texture *, std::vector<Point>> edges;
static double outside(const Draw &d, double w, double h) {
    if (d.alpha < .12) return 0.;
    const auto &tex = *d.sprite.image;
    auto r = d.sprite.rect;
    auto &outline = edges[&tex];
    auto excursion = [&](Point p) {
        auto q = d.matrix(p);
        return std::max({0., -q.x, -q.y, q.x - w, q.y - h});
    };
    Point corners[] = {r.origin, r.origin + Point{r.size.width, 0}, r.origin + Point{0, r.size.height},
                       r.origin + Point{r.size.width, r.size.height}};
    double excess = 0.;
    for (auto p : corners)
        excess = std::max(excess, excursion(p));
    if (excess <= .04) return 0.;
    if (outline.empty()) {
        for (int y = 0; y < tex.height; y++) {
            int left = tex.width, right = -1;
            for (int x = 0; x < tex.width; x++) {
                auto b = y * tex.width + x;
                if (tex.coverage[b >> 3] & (1 << (b & 7))) {
                    left = std::min(left, x);
                    right = x;
                }
            }
            if (right < 0) continue;
            for (int x : {left, right})
                outline.push_back(r.origin + Point{(x + .5) * r.size.width / tex.width,
                                                   (y + .5) * r.size.height / tex.height});
        }
    }
    excess = 0.;
    for (auto p : outline)
        excess = std::max(excess, excursion(p));
    return excess;
}
static void confirmBalls(const Scene &s) {
    for (const auto &d : s.layers())
        if (d.name != "shell") {
            auto m = d.matrix;
            assert(std::abs(m.a * m.a + m.b * m.b - 1.) < 1e-9);
            assert(std::abs(m.c * m.c + m.d * m.d - 1.) < 1e-9);
            assert(std::abs(m.a * m.c + m.b * m.d) < 1e-9);
        }
}
static Pick byKey(std::string key) {
    for (auto p : album())
        if (p.card().key == key) return p;
    throw std::runtime_error("No such entry: " + key);
}
static void libraryTests() {
    assert(catalog().size() == 30 && album().size() == 39);
    auto desk = restore("");
    assert(desk.pets.size() == 1 && desk.pets.front().pick.card().key == "pink" &&
           desk.pets.front().pick.members == 1);
    assert(!desk.options.stand && !desk.hidden);
    auto d = restore(
        "Mayday 1\n200 1 0 0 0 0\npet hello rewind 5 1 -7 92\npet band chorus 31 0 0 0\npet old bogus 3 0 0 0\nlast hello rewind 5\n");
    assert(d.pets.size() == 2 && d.pets[0].pick.id == "loves" && d.pets[0].pick.members == 5);
    assert(d.pets[1].pick.id == "chorus" && d.memory("loves").members == 5);
    assert(d.pets[0].placed && d.pets[0].position.x == -7);
    assert(encode(restore(encode(d))) == encode(d));
    auto trio = byKey("giant");
    assert(trio.optionCount() == 4 && trio.active() == 7);
    select(trio, trio.option(2));
    assert(trio.members == 1);
    select(trio, trio.option(3));
    assert(trio.members == 5);
    assert(!trio.toggle(Masa));
    select(trio, 0);
    assert(trio.members == 7);
    assert(turn(0, -1) == 38 && turn(38, 1) == 0);
    for (auto p : album())
        assert(album().at(page(p)).card().key == p.card().key);
    for (auto [term, expected] : std::map<std::string, std::string>{{"三好", "seats"},
                                                                    {"校服", "school"},
                                                                    {"倔强卜", "blue"},
                                                                    {"蓝格子", "rewind"},
                                                                    {"小玫瑰", "srrose"},
                                                                    {"金色小台", "giant"},
                                                                    {"飞天巴士", "express"},
                                                                    {"l o V E", "stadium"},
                                                                    {"青苹果", "apple"},
                                                                    {"金多虾", "shrimp"},
                                                                    {"鼓手和女儿", "family"}}) {
        auto matches = search(term);
        if (matches.empty() || matches.front().pick(desk).card().key != expected) {
            std::cerr << "Search mismatch: " << term << "\n";
            std::abort();
        }
    }
    assert(search("not a style").empty());
}
static void interaction(Library &lib) {
    Scene s(lib, byKey("bunny"));
    for (int i = 0; i < 162; i++)
        s.advance(.016, {{256, 309}, 2., true});
    assert(s.age() > 1.7 && s.age() < 1.9);
    for (int i = 0; i < 120; i++)
        s.advance(.016);
    assert(s.age() > 3.25);
    stage::Chorus game;
    for (int i = 0; i < 4; i++) {
        game.key({143. + 171 * i, 85});
        for (int j = 0; j < 15; j++)
            game.tick(1. / 60.);
        for (int k = 0; k <= i; k++)
            assert(game.light[k] > .95);
    }
    assert(game.finale < .3);
    for (int j = 0; j < 180; j++)
        game.tick(1. / 60.);
    for (auto f : game.light)
        assert(f < .001);
    game.key({143, 85});
    game.key({483, 85});
    assert(!game.prefix);
    for (int rate : {24, 30, 60, 120}) {
        Scene show(lib, byKey("stadium"));
        for (int i = 0; i < 4; i++) {
            double age = show.age();
            show.tap({155. + 171 * i, 147});
            if (i) assert(show.age() == age);
            for (int j = 0; j < rate / 4; j++)
                show.advance(1. / rate);
            int lit = 0;
            for (auto &d : show.layers())
                if (d.name == "gold" && d.alpha > .8) ++lit;
            assert(lit == i + 1);
        }
        for (int i = 0; i < rate / 3; i++)
            show.advance(1. / rate);
        int hearts = 0;
        for (auto &d : show.layers())
            if (d.name == "heart" && d.alpha > .88) ++hearts;
        assert(hearts == 4);
        for (int i = 0; i < 5 * rate; i++)
            show.advance(1. / rate);
        assert(show.age() >= 9.);
    }
    Scene a(lib, byKey("apple"));
    a.tap({270, 310});
    for (int i = 0; i < 53; i++)
        a.advance(.016);
    double before = a.age();
    a.tap({320, 310});
    assert(a.age() == before);
    for (int i = 0; i < 204; i++)
        a.advance(.016);
    assert(a.age() < 1.55);
    a.advance(.05, {{}, 1., false, false, true});
    assert(a.age() >= 9.);
}
struct Audit {
    size_t active = 0, decodes = 0, casts = 0, frames = 0;
    std::map<std::string, double> clipped, jerks;
    Library library;
    Audit(const char *folder)
        : library(folder, [this](const uint8_t *data, size_t size) {
              ++decodes;
              png(data, size);
              ++active;
              return std::shared_ptr<void>(new int(0), [this](void *v) {
                  delete static_cast<int *>(v);
                  --active;
              });
          }) {}
    void check(Pick p) {
        assert(active == 0);
        edges.clear();
        Scene live(library, p, p.card().key == "seats");
        assert(!live.contains({-1., -1.}) && live.layers().size() > 1);
        size_t count = decodes;
        assert(active > 0);
        {
            Scene second(library, p, p.card().key == "seats");
            assert(second.pixels(second.layers()[0].sprite) == live.pixels(live.layers()[0].sprite));
            assert(decodes == count);
        }
        const auto &key = p.card().key;
        double unit = live.desiredHeight() / live.height();
        bool all = p.active() == p.available();
        double dt = 1. / 60.;
        bool moved = false;
        for (double x : {.14, .53, .86}) {
            if (!all && x != .53) continue;
            Command cursor{{live.width() * x, live.height() * .59}, 1. / unit};
            for (int i = 0; i < 36; i++)
                live.advance(dt, cursor);
            Score last = live.layers(), prior = last;
            for (int i = 0; i < 375; i++) {
                if (i == 5) live.tap(cursor.mouse);
                cursor.held = (i > 310 && i < 349);
                cursor.drag = i >= 323 && i < 349;
                live.advance(dt, cursor);
                ++frames;
                const auto &current = live.layers();
                assert(last.size() == current.size());
                if (p.id == "orbs") confirmBalls(live);
                for (size_t j = 0; j < current.size(); ++j) {
                    const auto &d = current[j], &a = last[j], &b = prior[j];
                    assert(a.name == d.name && a.sprite.image == d.sprite.image);
                    assert(live.pixels(d.sprite));
                    Point c = d.sprite.center();
                    double dist = unit * length(d.matrix(c) - a.matrix(c));
                    assert(std::isfinite(dist) && d.alpha >= 0. && d.alpha <= 1.);
                    if (dist > .035 && d.alpha > .3 && i < 275) moved = true;
                    if (auto extra = outside(d, live.width(), live.height()); extra > 1.3) {
                        auto &result = clipped[key + "." + d.name];
                        result = std::max(result, extra);
                    }
                    if (i > 2 && std::min({d.alpha, a.alpha, b.alpha}) > .3) {
                        for (double fraction : {.1, .5, .9}) {
                            auto r = d.sprite.rect;
                            auto u = r.origin + Point{fraction * r.size.width, fraction * r.size.height};
                            double jump = unit * length(d.matrix(u) + b.matrix(u) - a.matrix(u) * 2);
                            if (jump > 2.5) {
                                auto &result = jerks[key + "." + d.name];
                                result = std::max(result, jump);
                            }
                        }
                    }
                }
                prior = std::move(last);
                last = current;
                assert(count == decodes);
            }
            cursor.quiet = true;
            live.advance(dt, cursor);
            assert(live.age() >= 9.);
        }
        if (!moved) {
            std::cerr << "No reaction for " << key << std::endl;
            std::abort();
        }
        ++casts;
    }
};
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    libraryTests();
    Audit a(argv[1]);
    interaction(a.library);
    for (auto p : album()) {
        if (!p.selectable())
            a.check(p);
        else
            for (int m = 1; m <= everyone; m++)
                if ((m & p.available()) == m) {
                    p.members = m;
                    a.check(p);
                }
    }
    for (auto &[name, n] : a.clipped)
        std::cerr << "Out of bounds " << name << " " << n << "\n";
    for (auto &[name, n] : a.jerks)
        std::cerr << "Abrupt " << name << " " << n << "\n";
    std::cout << album().size() << " scenes, " << a.casts << " casts, " << a.frames << " ticks, " << a.active
              << " textures retained\n";
    return !a.clipped.empty() || !a.jerks.empty() || a.active > 0;
}
