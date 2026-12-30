#pragma once
#include "Models.hpp"
namespace show {
inline double envelope(double t, double in, double hold, double out) {
    return ease(t / in) * (1. - ease((t - in - hold) / out));
}
inline double syllable(double t) {
    return .48 + .21 * wave(2.62 * t + .12) + .175 * wave(1.78 * t + .75) + .105 * wave(3.85 * t + .45);
}
struct Command {
    Point mouse{-8000., -8000.};
    double pxPerPoint = 3.4;
    bool held = false, drag = false, quiet = false;
};
struct Acting {
    Model model = Model::Other;
    Point center[5]{};
    Point gaze[5]{};
    double attention[5]{}, roll[5]{};
    double blink[5]{};
    double time = 0., action = 9., squeeze = 0., lift = 0., contact = 0., breath = 0.;
    int hit = 0, count = 0;
    int n = 0;
    Point anchor, pending;
    bool queued = false, impulse = false;
    bool quiet = false;
    double pressAge = 0., glance[2]{9., 9.};
    bool holding = false;
    double tempo = 1.;
    explicit Acting(Model k = Model::Other) : model(k) {
        auto add = [&](double x, double y) { center[n++] = {x, y}; };

        switch (k) {
            case Model::Ball:
                add(182, 170);
                break;
            case Model::Bun:
                add(316, 214);
                add(131, 424);
                break;
            case M::E07:
                add(83, 132);
                add(201, 158);
                add(318, 118);
                add(435, 137);
                add(544, 152);
                break;
            case M::F13:
                add(485, 468);
                break;
            case M::G01:
                add(185, 380);
                break;
            case M::G02:
                add(224, 358);
                break;
            case M::H04:
                add(114, 133);
                add(283, 239);
                add(458, 128);
                break;
            case M::Stage:
            case M::Other:
                break;
            default:
                if (orb(k)) add(181., 168.);
                break;
        }
    }
    int choose(Point p) const {
        if (model == Model::Bun) return (p.y > 355 && p.x < 245) ? 1 : 0;
        if (model == M::H04) return p.x < 197 ? 0 : p.x > 372 ? 2 : 1;
        if (n > 1) {
            int pick = 0;
            for (int i = 1; i < n; i++)
                if (length(p - center[i]) < length(p - center[pick])) pick = i;
            return pick;
        }
        return 0;
    }
    double runningTime() const { return duration(model); }
    double delay(int idx) const {
        if (hit >= n) return idx * .095;
        return stagger(hit, idx);
    }
    double local(int idx) const { return action - delay(idx); }
    void beginGesture(Point where) {
        anchor = where;
        hit = choose(where);
        ++count;
        action = 0.;
        impulse = squeeze > -.18;
    }
    void release(Point where) {
        bool consumed = holding;
        holding = false;
        pressAge = 0.;
        if (!consumed) tap(where);
    }
    void tap(Point where) {
        if (quiet) return;
        if (model == Model::Bun && action < 2.62) {
            // Touching a face during the pull makes that face straighten
            // and turn back. Never enqueue a second long lift by accident.
            glance[choose(where)] = 0.;
            return;
        }
        // Finish the active gesture with its own easing. The most recent
        // request wins. Never snap a lifted hand back to its resting pose.
        if (action < runningTime()) {
            if (action > .077 || choose(where) != hit) {
                queued = true;
                pending = where;
            }
        } else
            beginGesture(where);
    }
    double idxDirection(int i) const {
        if (n == 1)
            return std::abs(anchor.x - center[0].x) > 24. ? (anchor.x > center[0].x ? 1. : -1.)
                                                          : (count % 2 ? 1. : -1.);
        return i == hit ? (i == n - 1 ? -1. : 1.) : i < hit ? 1. : -1.;
    }
    double react(int idx) const {

        if (model == Model::Bun) {
            const double t = action - (idx == hit ? 0. : .14);
            return envelope(t, .25, 2.30, .52) * (1. - .66 * envelope(t - .56, .27, .22, .38));
        }
        if (model == Model::Ball) return envelope(action, .17, .32, .47);

        if (orb(model)) return envelope(action, .226, runningTime() - .83, .55);
        return envelope(local(idx), .245, std::max(.12, runningTime() - .835 - (n == 1 ? 0. : .55)), .51);
    }
    bool advance(double elapsed, Command input) {
        auto dt = std::clamp(elapsed, 0., .085);
        quiet = input.quiet;
        if (quiet) {
            for (int i = 0; i < n; i++) {
                gaze[i] = {};
                attention[i] = blink[i] = roll[i] = 0;
            }
            pressAge = 0.;
            glance[0] = glance[1] = 9.;
            holding = false;
            queued = false;
            action = 9;
            tempo = 1.;
            breath = 0;
            squeeze = lift = contact = 0;
            return false;
        }
        time += dt;
        // A grab supersedes any unfinished tap pressure. Otherwise a very
        // short drag can release into the tail of the previous compression.
        if (input.drag) {
            queued = false;
            impulse = false;
        }
        if (model == Model::Bun) {
            for (double &v : glance)
                v = std::min(9., v + dt);
            if (input.held && !input.drag) {
                pressAge += dt;
                if (pressAge >= .30 && !holding && (action >= runningTime() || action < 2.045)) {
                    holding = true;
                    if (action >= runningTime()) beginGesture(input.mouse);
                }
            } else {
                holding = false;
                pressAge = 0.;
            }
        }
        tempo = follow(tempo, queued && !holding ? 1.15 : 1., dt, .16);
        double next = std::min(9., action + dt * tempo);
        // Stop only on the high, level portion of the arc. Breathing and
        // gaze stay live. A drag or release smoothly finishes the same lift.
        action = holding ? std::min(next, std::max(action, 1.81)) : next;
        if (queued && action >= runningTime()) {
            queued = false;
            beginGesture(pending);
        }
        const double phase = .176 * (int)model;
        double rate = 4.18 + .187 * ((int)model % 7);
        breath = wave(time / rate + phase) * .88 + .12 * wave(2. * time / rate + phase * 2. - .18);
        double idlePress = orb(model) && impulse ? -.60 * envelope(action, .061, .009, .174) : 0.;
        double goal = input.drag ? .74 : (input.held ? -1. : idlePress);
        squeeze = follow(squeeze, goal, dt, input.held ? .054 : .083);
        lift = follow(lift, input.drag ? 1. : 0., dt, .104);
        contact = follow(contact, input.held && !input.drag ? 1. : 0., dt, .079);
        bool fast = input.held || std::abs(goal - squeeze) > .002 || lift > .002 || contact > .002 ||
                    action < std::max(2.32, runningTime() + .08);
        for (int i = 0; i < n; ++i) {
            Point d = (input.mouse - center[i]) * (1. / std::max(.02, input.pxPerPoint));
            double r = length(d);
            double proximity = 1. - ease((r - 83.) / 132.);
            Point target = d * (proximity / std::hypot(r, 29.));
            if (orb(model) && action < runningTime()) {
                double notice = react(i);
                Point direction = anchor - center[i];
                if (length(direction) < 26.) direction = {count % 2 ? 10. : -10., -42.};
                direction = direction * (1. / std::max(length(direction), 1.));
                target = target * (1. - notice) + direction * notice;
            }
            gaze[i].x = follow(gaze[i].x, target.x, dt, .086);
            gaze[i].y = follow(gaze[i].y, target.y, dt, .086);
            attention[i] = follow(attention[i], proximity, dt, .139);
            if (length(target - gaze[i]) > .006 || std::abs(attention[i] - proximity) > .01) fast = true;
            if (customTilt(model)) {
                // A single rigid rotation carries eyes, nose, mouth and cheeks
                // together. Focus settles first, the face follows a little later.
                double goalAngle = 0., interest = react(i);
                if (orb(model)) {
                    double side = std::abs(anchor.x - center[i].x) > 23. ? (anchor.x > center[i].x ? 1. : -1.)
                                                                         : (count % 2 ? 1. : -1.);
                    M unit = model;
                    double peak = unit == M::F13                     ? 5.2
                                  : unit == M::F04 || unit == M::F10 ? 9.3
                                  : unit == M::F06 || unit == M::F12 ? 11.6
                                  : unit == M::F05 || unit == M::F11 ? 16.5
                                                                     : 15.;
                    double swivel = unit == M::Ball ? 0. : ease((local(i) - .48) / .52);
                    double study = unit == M::F03 || unit == M::F09 || unit == M::F13 ? 1.65 : .27;
                    goalAngle = ((unit == M::F13 ? 3. : 7.7) * target.x + 2.7 * lift) * (1. - interest) +
                                side * peak * interest * (1. - study * swivel);
                } else if (model == M::Bun) {
                    double meet = (i == 0 ? -12.8 : 13.9) * (1. - .82 * envelope(glance[i], .128, .09, .29));
                    goalAngle = (5.7 * target.x + (i == 0 ? -1. : 1.) * lift * 3.5) * (1. - interest) +
                                meet * interest;
                } else {
                    double dir = idxDirection(i);
                    goalAngle = (target.x * 5.4 - 2. * lift) * (1. - interest) +
                                interest * dir * (9.4 + 3.5 * wave(.73 * local(i) - .14 * i));
                }
                roll[i] = follow(roll[i], goalAngle, dt, .123);
                if (std::abs(roll[i] - goalAngle) > .055) fast = true;
            }
            if (!customTilt(model)) {
                double period = 4.73 + .33 * i + .11 * ((int)model % 7);
                // A slow independent drift breaks the metronomic group blink.
                double clock = time + .31 * (wave(time / 11.6 + phase) - wave(phase));
                double beat = fmod(clock + period * fmod(.277 * i + .154 * (int)model + .33, 1.), period);
                blink[i] = envelope(beat, .088, .024, .145);
                if (i % 2 == 0 && fmod(time + phase, 13.87) < .34)
                    blink[i] = std::max(blink[i], envelope(fmod(time + phase, 13.87), .088, .018, .131));
                if (beat < .35 || beat > period - .11 || blink[i] > .002) fast = true;
            }
        }
        return fast;
    }
};
} // namespace show
