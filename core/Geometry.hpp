#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cassert>
#include <cstring>
#include <map>
#include <vector>
#include <memory>
#include <functional>
#include <string>
#include <stdexcept>

namespace show {
struct Point {
    double x = 0, y = 0;
};
inline Point operator+(Point a, Point b) {
    return {a.x + b.x, a.y + b.y};
}
inline Point operator-(Point a, Point b) {
    return {a.x - b.x, a.y - b.y};
}
inline Point operator*(Point a, double k) {
    return {a.x * k, a.y * k};
}
inline double length(Point a) {
    return std::hypot(a.x, a.y);
}
inline double sq(double t) {
    return t * t;
}
inline double sat(double t) {
    return std::clamp(t, 0., 1.);
}
inline double ease(double t) {
    t = sat(t);
    return t * t * (3. - 2. * t);
}
inline double rad(double d) {
    return .017453292519943295 * d;
}
inline double wave(double cycles) {
    return std::sin(6.283185307179586 * cycles);
}
inline double mix(double a, double b, double d) {
    return a + (b - a) * d;
}
inline double follow(double a, double b, double dt, double rate) {
    return mix(a, b, -std::expm1(-dt / rate));
}
struct Matrix {
    double a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0;
    Point operator()(Point p) const { return {a * p.x + c * p.y + tx, b * p.x + d * p.y + ty}; }
    Matrix operator*(const Matrix &v) const {
        return {a * v.a + c * v.b, b * v.a + d * v.b,        a * v.c + c * v.d,
                b * v.c + d * v.d, a * v.tx + c * v.ty + tx, b * v.tx + d * v.ty + ty};
    }
};
inline Matrix shift(double x, double y) {
    return {1, 0, 0, 1, x, y};
}
inline Matrix shift(Point p) {
    return shift(p.x, p.y);
}
inline Matrix spin(double degrees) {
    double c = cos(rad(degrees)), s = sin(rad(degrees));
    return {c, s, -s, c, 0, 0};
}
inline Matrix stretch(double x, double y) {
    return {x, 0, 0, y, 0, 0};
}
inline Matrix about(Point p, Matrix m) {
    return shift(p) * m * shift(-p.x, -p.y);
}
inline Matrix joint(double x, double y, double angle) {
    return about({x, y}, spin(angle));
}
inline Matrix sizeAt(double x, double y, double sx, double sy) {
    return about({x, y}, stretch(sx, sy));
}
} // namespace show
