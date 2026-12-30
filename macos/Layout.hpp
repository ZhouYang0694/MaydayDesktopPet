#pragma once
#import <AppKit/AppKit.h>
#include "../core/Placement.hpp"
namespace layout {
using show::place::clamp;
inline show::place::Box box(NSRect r) {
    return {r.origin.x, r.origin.y, r.size.width, r.size.height};
}
inline NSRect rect(show::place::Box b) {
    return NSMakeRect(b.x, b.y, b.w, b.h);
}
inline NSPoint base(NSRect r) {
    return NSMakePoint(NSMidX(r), NSMinY(r));
}
inline NSRect place(NSSize size, NSPoint anchor, NSRect work, bool snap = false) {
    return rect(show::place::place({size.width, size.height}, {anchor.x, anchor.y}, box(work), snap));
}
inline std::vector<NSRect> rowLayout(const std::vector<NSSize> &sizes, NSRect work) {
    std::vector<show::place::Size> input;
    for (auto s : sizes)
        input.push_back({s.width, s.height});
    auto boxes = show::place::rowLayout(input, box(work));
    std::vector<NSRect> output;
    for (auto b : boxes)
        output.push_back(rect(b));
    return output;
}
inline NSRect freeSpot(NSRect wanted, NSRect area, const std::vector<NSRect> &occupied) {
    std::vector<show::place::Box> boxes;
    for (auto b : occupied)
        boxes.push_back(box(b));
    return rect(show::place::freeSpot(box(wanted), box(area), boxes));
}
} // namespace layout
