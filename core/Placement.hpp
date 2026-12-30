#pragma once
#include "Geometry.hpp"

// Use one bottom-up coordinate space for placement. Win32 inverts Y once
// when converting the working area and once when presenting each panel.
namespace show::place {
struct Size {
    double width = 0, height = 0;
};
struct Box {
    double x = 0, y = 0, w = 0, h = 0;
};
inline double left(Box b) {
    return b.x;
}
inline double right(Box b) {
    return b.x + b.w;
}
inline double top(Box b) {
    return b.y + b.h;
}
inline double bottom(Box b) {
    return b.y;
}
inline double midX(Box b) {
    return b.x + .5 * b.w;
}
inline double width(Box b) {
    return b.w;
}
inline double height(Box b) {
    return b.h;
}
inline Point makePoint(double x, double y) {
    return {x, y};
}
inline Box makeBox(double x, double y, double w, double h) {
    return {x, y, w, h};
}
inline bool intersects(Box a, Box b) {
    return left(a) < right(b) && left(b) < right(a) && bottom(a) < top(b) && bottom(b) < top(a);
}
inline bool contains(Box outer, Box b) {
    return left(b) >= left(outer) && bottom(b) >= bottom(outer) && right(b) <= right(outer) &&
           top(b) <= top(outer);
}
inline Box inset(Box b, double dx, double dy) {
    return {b.x + dx, b.y + dy, b.w - 2 * dx, b.h - 2 * dy};
}
inline Point base(Box rect) {
    return makePoint(midX(rect), bottom(rect));
}
inline double clamp(double x, double a, double b) {
    return std::clamp(x, a, std::max(a, b));
}
inline Box place(Size requested, Point base, Box area, bool snap = false) {
    double a = std::min({1., width(area) / requested.width, height(area) / requested.height});
    double w = clamp(round(requested.width * a), 1., floor(width(area)));
    double h = clamp(round(requested.height * a), 1., floor(height(area)));
    double x = clamp(round(base.x - w * .5), left(area), right(area) - w);
    double y = clamp(round(base.y), bottom(area), top(area) - h);
    if (snap) {
        if (x - left(area) <= 8)
            x = left(area);
        else if (right(area) - x - w <= 8)
            x = right(area) - w;
        if (y - bottom(area) <= 8)
            y = bottom(area);
        else if (top(area) - y - h <= 8)
            y = top(area) - h;
    }
    return makeBox(x, y, w, h);
}
// Pack complete horizontal rows above the Dock or taskbar, without changing the order.
// A large collection is fit as a group before applying manual placements.
struct Row {
    double width = 0, height = 0;
    size_t begin = 0, end = 0;
};
inline std::vector<Box> rowLayout(std::vector<Size> sizes, Box area) {
    if (sizes.empty()) return {};
    double W = std::max(2., floor(width(area))), H = std::max(2., floor(height(area) * .92));
    std::vector<Row> rows;
    std::vector<Size> dims;
    double spacing = 0.;
    auto attempt = [&](double scale) {
        spacing = std::max(2., round(17. * scale));
        rows.clear();
        rows.push_back({});
        dims.clear();
        double total = 0;
        for (size_t i = 0; i < sizes.size(); ++i) {
            auto sz = sizes[i];
            sz.width = std::max(1., round(sz.width * scale));
            sz.height = std::max(1., round(sz.height * scale));
            if (sz.width > W) return false;
            if (rows.back().width && rows.back().width + spacing + sz.width > W) {
                total += rows.back().height + spacing;
                rows.push_back({0., 0., i, i});
            }
            Row &row = rows.back();
            row.width += sz.width + (row.width ? spacing : 0.);
            row.height = std::max(row.height, sz.height);
            row.end = i + 1;
            dims.push_back(sz);
        }
        return total + rows.back().height <= H;
    };
    double size = 1.;
    if (sizes.size() <= 6) {
        double sum = 0.;
        for (auto sz : sizes)
            sum += sz.width;
        double fit = (W - 17. * (sizes.size() - 1)) / std::max(sum, 1.);
        if (fit > .77) size = std::min(1., fit);
    }
    for (int i = 0; i < 200 && !attempt(size); i++)
        size *= .95;
    if (dims.size() != sizes.size()) {
        attempt(.0001);
    }
    std::vector<Box> ans;
    double y = bottom(area);
    for (const auto &row : rows) {
        double x = floor(right(area) - row.width - std::min(12., (W - row.width) / 2.));
        for (size_t j = row.begin; j < row.end; ++j) {
            auto sz = dims[j];
            ans.push_back(makeBox(x, y, sz.width, sz.height));
            x += sz.width + spacing;
        }
        y += row.height + spacing;
    }
    return ans;
}
inline Box freeSpot(Box wanted, Box area, const std::vector<Box> &occupied) {
    auto clear = [&](Box q) {
        if (!contains(area, q)) return false;
        for (auto b : occupied)
            if (intersects(q, inset(b, -8, -8))) return false;
        return true;
    };
    if (clear(wanted)) return wanted;
    std::vector<double> xs{right(area) - width(wanted), left(area)}, ys{bottom(area)};
    for (auto box : occupied) {
        xs.push_back(left(box) - width(wanted) - 12);
        xs.push_back(right(box) + 12);
        ys.push_back(top(box) + 12);
    }
    std::sort(ys.begin(), ys.end());
    std::sort(xs.rbegin(), xs.rend());
    for (auto y : ys)
        for (auto x : xs) {
            Box candidate = makeBox(x, y, width(wanted), height(wanted));
            if (clear(candidate)) return candidate;
        }
    return Box{};
}
} // namespace show::place
