#pragma once
#include "Catalog.hpp"
#include <sstream>
#include <locale>
#include <iomanip>

namespace show {
inline bool sameChoice(const Pick &a, const Pick &b) {
    return a.id == b.id && a.index() == b.index() && a.active() == b.active();
}
inline bool selected(const Pick &p, int item) {
    return item == 0 ? p.active() == p.available() : p.active() != p.available() && p.contains(item - 1);
}
inline void select(Pick &p, int item) {
    if (!p.selectable() || item < 0 || item > 5) return;
    if (item == 0)
        p.members = p.available();
    else if (!(p.available() & (1 << (item - 1))))
        return;
    else if (p.active() == p.available())
        p.members = 1 << (item - 1);
    else
        p.toggle(item - 1);
}
inline const std::vector<Pick> &album() {
    static const auto all = [] {
        std::vector<Pick> result;
        for (const auto &style : catalog())
            for (int i = 0; i < int(style.cards.size()); i++) {
                Pick full{style.id, i, everyone};
                full.normalize();
                result.push_back(full);
            }
        return result;
    }();
    return all;
}
inline int page(const Pick &p) {
    int i = 0;
    for (auto &item : album()) {
        if (item.card().key == p.card().key) return i;
        ++i;
    }
    return 0;
}
inline int turn(int index, int delta) {
    int n = int(album().size());
    return (index + delta % n + n) % n;
}

// Store stable style and card keys. The order of the list is free to change.
// Hidden is transient, so an accidental hide cannot strand a pet on relaunch.
inline std::string encode(const Desk &desk) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(14);
    const auto &o = desk.options;
    out << "Mayday 1\n"
        << o.scale << ' ' << o.top << ' ' << o.pass << ' ' << o.quiet << ' ' << o.stand << ' ' << 0 << '\n';
    auto pick = [&](const Pick &p) { out << p.id << ' ' << p.card().key << ' ' << p.members; };
    for (auto &pet : desk.pets) {
        out << "pet ";
        pick(pet.pick);
        out << ' ' << pet.placed << ' ' << pet.position.x << ' ' << pet.position.y << '\n';
    }
    for (auto &item : desk.recalled) {
        out << "last ";
        pick(item.second);
        out << '\n';
    }
    return out.str();
}
inline Desk restore(const std::string &bytes) {
    Desk state;
    auto parse = [&]() {
        if (bytes.size() > 1024 * 1024) return;
        std::istringstream lines(bytes);
        lines.imbue(std::locale::classic());
        std::string row;
        if (!std::getline(lines, row) || row != "Mayday 1" || !std::getline(lines, row)) return;
        auto o = Options{};
        std::istringstream opts(row);
        opts.imbue(std::locale::classic());
        bool legacyDim;
        if (!(opts >> o.scale >> o.top >> o.pass >> o.quiet >> o.stand >> legacyDim)) return;
        o.validate();
        state.options = o;
        while (std::getline(lines, row)) {
            if (row.empty() || row.size() > 300) continue;
            std::istringstream in(row);
            in.imbue(std::locale::classic());
            std::string type, id, card;
            int mask = 0;
            if (!(in >> type >> id >> card >> mask)) continue;
            if (mask < 1 || mask > everyone) continue;
            // A card can move to a more fitting group between releases.
            const auto &all = album();
            auto it = std::find_if(all.begin(), all.end(), [&](auto &p) { return p.card().key == card; });
            if (it == all.end()) continue;
            Pick pick{it->id, it->variant, mask};
            pick.normalize();
            if (type == "last") {
                state.recalled[pick.id] = pick;
                continue;
            }
            Point position;
            bool placed;
            if (type != "pet" || !(in >> placed >> position.x >> position.y)) continue;
            if (!std::isfinite(position.x) || !std::isfinite(position.y) || std::abs(position.x) > 1e6 ||
                std::abs(position.y) > 1e6)
                placed = false;
            state.pets.push_back({state.next++, pick, placed, placed ? position : Point{}});
        }
    };
    parse();
    state.launch();
    return state;
}
} // namespace show
