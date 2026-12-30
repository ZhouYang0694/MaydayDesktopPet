#pragma once
#include "../Catalog.hpp"
#include "../Pack.hpp"

namespace show::stage {
// The sign is played on its own clock. Finishing LOVE need not restart
// the singer's longer movement, even when the four taps are close together.
struct Chorus {
    double light[4]{}, down[4]{}, hold[4]{}, timeout = 0, finale = 9;
    int prefix = 0;
    bool key(Point p) {
        if (p.x < 55 || p.x >= 745 || p.y < 0 || p.y > 154) return false;
        int i = std::clamp(int((p.x - 55) / 172.5), 0, 3);
        hold[i] = .17;
        prefix = i == prefix ? prefix + 1 : int(i == 0);
        timeout = 2.5;
        if (prefix == 4) {
            prefix = 0;
            if (finale >= 1.65) finale = 0;
        }
        return true;
    }
    bool tick(double dt) {
        timeout = std::max(0., timeout - dt);
        if (!timeout) prefix = 0;
        finale = std::min(9., finale + dt);
        bool fast = finale < 1.9;
        for (int i = 0; i < 4; i++) {
            bool hit = hold[i] > 0;
            hold[i] = std::max(0., hold[i] - dt);
            bool lit = hit || i < prefix || finale < 1.15;
            down[i] = follow(down[i], hit ? 1. : 0., dt, hit ? .043 : .089);
            light[i] = follow(light[i], lit ? 1. : 0., dt, lit ? .041 : .136);
            fast |= light[i] > .001;
        }
        return fast;
    }
};
struct Motion {
    double clock = 0, age = 9, lengthSec = 3.25, breath = 0, drag = 0, press = 0, cadence = 1;
    Point aim{}, focus{}, next{};
    int take = 0;
    bool queued = false, still = false, manual = false;
    Chorus love;
    void start(Point where, double offset = 0) {
        focus = where;
        age = offset;
        ++take;
        cadence = 1;
        queued = false;
    }
    void tap(Point p, bool sign) {
        if (still) return;
        bool key = sign && love.key(p);
        if (age >= lengthSec) {
            start(p);
            manual = key;
        } else if (key)
            manual = true;
        else if (!key && age > .12) {
            next = p;
            queued = true;
        }
    }
    bool tick(double dt, Command c, Point center, bool sign) {
        if (c.quiet) {
            auto duration = lengthSec;
            *this = Motion{};
            lengthSec = duration;
            still = true;
            return false;
        }
        still = false;
        if (c.drag) queued = false;
        clock += dt;
        breath = wave(clock * .291) * .83 + wave(clock * .584) * .17;
        double held = c.held && !c.drag;
        press = follow(press, held, dt, .064);
        drag = follow(drag, c.drag ? 1. : 0., dt, .103);
        auto delta = (c.mouse - center) * (1. / std::max(.001, c.pxPerPoint));
        double r = length(delta);
        auto target = delta * ((1. - ease((r - 150) / 155.)) / std::hypot(r, 41.));
        aim = aim + (target - aim) * (-std::expm1(-dt / .105));
        bool busy = c.held || c.drag || drag > .001 || press > .001 || length(aim - target) > .009;
        if (sign) busy |= love.tick(dt);
        if (age < lengthSec) {
            cadence = follow(cadence, queued ? 1.18 : 1., dt, .21);
            age += dt * cadence;
            if (age >= lengthSec) {
                if (queued) {
                    start(next, age - lengthSec);
                    manual = false;
                } else
                    age = 9.;
            }
            busy = true;
        }
        return busy;
    }
    double blink(int i) const {
        if (still) return 0.;
        double period = 4.52 + .19 * i;
        return envelope(std::fmod(clock + 1.42 + .97 * i, period), .092, .034, .139);
    }
    bool blinking(int faceMask) const {
        if (still) return false;
        for (int i = 0; i < 5; i++) {
            if (!(faceMask & (1 << i))) continue;
            double phase = std::fmod(clock + 1.42 + .97 * i, 4.52 + .19 * i);
            if (phase < .29 || phase > 4.4 + .19 * i) return true;
        }
        return false;
    }
};
// All points are authored in a local 800-unit artboard. A scene emits an
// ordered, stable set of layers. Multiple windows share immutable textures.
struct Pose {
    Player put;
    const Pick &pick;
    const Motion &m;
    bool stand;
    double t, b, x, y, grab, pressure;
    Pose(Player p, const Pick &sel, const Motion &motion, bool shelf)
        : put(p), pick(sel), m(motion), stand(shelf), t(m.age), b(m.breath), x(m.aim.x), y(m.aim.y),
          grab(m.drag), pressure(m.press) {}
    double beat(double begin, double attack, double stay, double decay) const {
        return envelope(t - begin, attack, stay, decay);
    }
    double dir() const { return m.focus.x < put.art.w * .5 ? -1. : 1.; }
    Matrix turn(Point pivot, double tilt, double dx = 0, double dy = 0) const {
        return shift(dx, dy) * about(pivot, spin(tilt));
    }
    Matrix breathe(double h, double cx) const {
        return sizeAt(cx, h, 1. + .009 * pressure - .006 * grab,
                      1. + .004 * b - .014 * pressure + .011 * grab);
    }
    void face(int i, Matrix mat, double blink = 0, double sing = 0, double look = 1., double tilt = 0) const {
        const auto n = std::to_string(i);
        for (auto side : {"l", "r", "s"}) {
            auto key = n + side;
            auto it = put.art.parts.find(key);
            if (it == put.art.parts.end()) continue;
            auto &sprite = it->second;
            auto center = sprite.center();
            double w = sprite.rect.size.width;
            bool lip = *side == 's';
            double f = lip ? sat(sing) : std::max(sat(blink), m.blink(i));
            double k = lip ? .026 : .065;
            auto at = mat * shift(x * w * k * look, y * w * k * look);
            auto aperture = lip ? 1. + f * .70 : 1. - f * .86;
            put(key,
                at * about(center, spin(tilt) * stretch(lip ? 1. - f * .13 : 1., aperture) * spin(-tilt)));
        }
    }
    void note(Matrix base, Point pos, double at, double dx, double dy, double scale = 1.) const {
        cue::floatNote(put, base, pos, t - at, dx, dy, scale, .96);
    }
    void sparkle(Matrix base, Point pos, double at, double scale = 1.) const {
        cue::sparkle(put, "star", base, pos, t - at, scale, .61);
    }
    void pop(const char *key, Point pos, double when, double scale, double rotation = 0.) const {
        double p = sat((t - when) / .94), s = scale * (.5 + .5 * ease(p / .36));
        put(key, shift(pos) * shift(8 * wave(p), -58 * p) * spin(rotation + 11 * wave(p)) * stretch(s, s),
            envelope(p, .17, .44, .39));
    }
    void blue() const;
    void rose() const;
    void shrimp() const;
    void apple() const;
    void balloon() const;
    void racer() const;
    void pepsi() const;
    void thai() const;
    void orbit() const;
    void stadium() const;
    void express() const;
    void roadster() const;
    void giant() const;
    void seats() const;
    void school() const;
    void graduation() const;
    void park() const;
    void parkseat() const;
    void threeguitar() const;
    void horizon() const;
    void handrose() const;
    void family() const;
    void circle() const;
    void backroom() const;
    void first() const;
    void loves() const;
    void rewind() const;
    void poem() const;
    void autobio() const;
    void chorus() const;
    void hello() const;
};
struct Script {
    double size; // nominal desktop height at 100%
    double duration, side, top, bottom;
    void (Pose::*play)() const;
};
inline const std::map<std::string, Script> &scripts() {
    static const std::map<std::string, Script> book = {
        {"blue", {166, 3.15, 32, 55, 20, &Pose::blue}},
        {"srrose", {153, 3.15, 15, 50, 15, &Pose::rose}},
        {"shrimp", {135, 2.84, 12, 53, 20, &Pose::shrimp}},
        {"apple", {209, 3.67, 10, 36, 5, &Pose::apple}},
        {"balloon", {212, 3.78, 65, 74, 6, &Pose::balloon}},
        {"racer", {211, 3.36, 15, 69, 7, &Pose::racer}},
        {"pepsi", {199, 3.57, 12, 37, 10, &Pose::pepsi}},
        {"thai", {198, 3.54, 5, 36, 5, &Pose::thai}},
        {"orbit", {208, 4.25, 65, 84, 16, &Pose::orbit}},
        {"stadium", {199, 4.9, 12, 60, 12, &Pose::stadium}},
        {"express", {222, 4.52, 91, 44, 15, &Pose::express}},
        {"roadster", {201, 3.87, 44, 47, 17, &Pose::roadster}},
        {"giant", {218, 4.15, 62, 58, 12, &Pose::giant}},
        {"seats", {171, 3.88, 13, 32, 15, &Pose::seats}},
        {"school", {181, 3.43, 20, 33, 16, &Pose::school}},
        {"graduation", {162, 3.85, 20, 40, 15, &Pose::graduation}},
        {"park", {190, 3.94, 15, 34, 8, &Pose::park}},
        {"parkseat", {203, 4.31, 20, 34, 16, &Pose::parkseat}},
        {"threeguitar", {184, 3.71, 15, 47, 9, &Pose::threeguitar}},
        {"horizon", {199, 4.44, 15, 38, 8, &Pose::horizon}},
        {"handrose", {180, 3.99, 11, 28, 8, &Pose::handrose}},
        {"family", {186, 3.94, 20, 36, 9, &Pose::family}},
        {"circle", {191, 4.7, 39, 55, 34, &Pose::circle}},
        {"backroom", {203, 4.40, 15, 26, 7, &Pose::backroom}},
        {"first", {191, 3.92, 14, 29, 8, &Pose::first}},
        {"loves", {145, 3.47, 15, 34, 9, &Pose::loves}},
        {"rewind", {167, 3.74, 23, 33, 10, &Pose::rewind}},
        {"poem", {185, 3.91, 12, 21, 10, &Pose::poem}},
        {"autobio", {158, 4.33, 15, 35, 8, &Pose::autobio}},
        {"chorus", {170, 3.98, 30, 44, 8, &Pose::chorus}},
        {"hello", {152, 3.68, 22, 42, 9, &Pose::hello}}};
    return book;
}
} // namespace show::stage
#include "Garden.hpp"
#include "Solo.hpp"
#include "Concert.hpp"
#include "Classmates.hpp"
#include "Duets.hpp"
#include "Albums.hpp"
#include "Together.hpp"
