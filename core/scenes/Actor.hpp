#pragma once
#include "../Catalog.hpp"
#include "../Pack.hpp"
namespace show {
struct Actor {
    std::shared_ptr<const Rig> art;
    Acting m;
    int member;
    Point origin{};
    double scale = 1., delay = -1.;
    Point pending{};
    Actor(std::shared_ptr<const Rig> rig, int person) : art(std::move(rig)), m(art->model), member(person) {}
    double width() const { return art->art.w * scale; }
    double height() const { return art->art.h * scale; }
    Point local(Point p) const { return (p - origin) * (1. / scale); }
    Matrix axis() const { return shift(origin) * stretch(scale, scale); }
    void at(double x, double y, double unit) {
        origin = {x, y};
        scale = unit;
    }
    bool tick(double dt, Command c) {
        if (c.drag || c.quiet) delay = -1;
        if (delay >= 0) {
            delay -= dt;
            if (delay <= 0) {
                m.tap(pending);
                delay = -1;
            }
        }
        c.mouse = local(c.mouse);
        c.pxPerPoint /= scale;
        return m.advance(dt, c) || delay >= 0;
    }
};
} // namespace show
