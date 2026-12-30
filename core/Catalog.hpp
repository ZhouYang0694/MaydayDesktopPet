#pragma once
#include "Geometry.hpp"
#include <string_view>

namespace show {
struct Card {
    std::string key, variant, title, story, hint, credit, source;
    bool chooseMembers;
    std::string tags;
    std::vector<int> cast; // optional left-to-right roster for this scene
};
struct Style {
    std::string id, name, section;
    std::vector<Card> cards;
};
inline const std::vector<Style> &catalog() {
    static const std::vector<Style> items = {
#include "Collection.inc"
    };
    return items;
}
inline const Style *findStyle(std::string_view id) {
    for (auto &style : catalog())
        if (style.id == id) return &style;
    return nullptr;
}
enum Member : int { Ashin, Monster, Stone, Masa, Ming };
constexpr int everyone = 31;
constexpr std::array<const char *, 5> names = {"阿信", "怪兽", "石头", "玛莎", "冠佑"};
constexpr std::array<int, 5> stageOrder = {Stone, Monster, Ashin, Masa, Ming};
constexpr std::array<int, 5> colorOrder = {Ashin, Monster, Stone, Masa, Ming};
struct Pick {
    std::string id = "orbs";
    int variant = 0;
    int members = 1; // pink sphere only on first use
    const Style &style() const {
        auto s = findStyle(id);
        return s ? *s : catalog().front();
    }
    int index() const { return std::clamp(variant, 0, int(style().cards.size()) - 1); }
    const Card &card() const { return style().cards[index()]; }
    bool selectable() const { return card().chooseMembers; }
    int available() const {
        if (card().cast.empty()) return everyone;
        int mask = 0;
        for (int i : card().cast)
            mask |= 1 << i;
        return mask;
    }
    // Older preferences may contain five members, or only a member outside
    // this photograph. Keep the overlap, falling back to the pictured cast.
    int active() const {
        int mask = available();
        int subset = members & mask;
        return subset ? subset : mask;
    }
    bool contains(int i) const { return i >= 0 && i < 5 && bool(active() & (1 << i)); }
    const char *groupLabel() const {
        return card().cast.empty() ? "全员" : card().cast.size() == 3 ? "三人" : "合照";
    }
    // Segment zero selects the whole pictured cast. All other items retain
    // the stable member IDs used by the two native pickers and preferences.
    int optionCount() const { return card().cast.empty() ? 6 : 1 + int(card().cast.size()); }
    int option(int slot) const { return slot && !card().cast.empty() ? 1 + card().cast.at(slot - 1) : slot; }
    const char *optionLabel(int slot) const { return slot ? names[option(slot) - 1] : groupLabel(); }
    int count() const {
        int c = 0;
        for (int i = 0; i < 5; i++)
            if (contains(i)) c++;
        return c;
    }
    void normalize() {
        if (!findStyle(id)) id = catalog().front().id;
        variant = index();
        members &= everyone;
        if (!members) members = 1;
        members = active();
    }
    bool toggle(int i) {
        if (!selectable() || i < 0 || i >= 5 || !(available() & (1 << i))) return false;
        members = active();
        if (members == (1 << i)) return false;
        members ^= 1 << i;
        return true;
    }
    std::string label() const {
        if (!selectable()) return card().title;
        std::string s = card().variant.empty() ? style().name : card().variant;
        s += " · ";
        if (active() == available()) return s + groupLabel();
        bool first = true;
        for (int i = 0; i < 5; i++)
            if (contains(i)) {
                if (!first) s += "、";
                s += names[i];
                first = false;
            }
        return s;
    }
    static Pick standard(const std::string &id) { return {id, 0, id == "orbs" ? 1 : everyone}; }
};
struct Options {
    int scale = 100;
    bool top = true, pass = false, quiet = false, stand = false;
    void validate() { scale = std::clamp(scale, 50, 200); }
};
struct Pet {
    int id = 0;
    Pick pick;
    bool placed = false;
    Point position; // centre of the bottom edge in native screen coordinates
};
struct Desk {
    Options options;
    std::vector<Pet> pets;
    std::map<std::string, Pick> recalled;
    int next = 1;
    bool hidden = false;
    Pet *find(int id) {
        for (auto &p : pets)
            if (p.id == id) return &p;
        return nullptr;
    }
    const Pet *find(int id) const {
        for (auto &p : pets)
            if (p.id == id) return &p;
        return nullptr;
    }
    Pick memory(const std::string &style) const {
        auto it = recalled.find(style);
        return it == recalled.end() ? Pick::standard(style) : it->second;
    }
    int put(Pick p, int replace = 0) {
        p.normalize();
        hidden = false;
        recalled[p.id] = p;
        if (auto pet = find(replace)) {
            pet->pick = p;
            return pet->id;
        }
        auto id = next++;
        pets.push_back({id, p, false, {}});
        return id;
    }
    void remove(int id) {
        pets.erase(std::remove_if(pets.begin(), pets.end(), [&](const Pet &p) { return p.id == id; }),
                   pets.end());
    }
    void solo(int id) {
        if (!find(id)) return;
        pets.erase(std::remove_if(pets.begin(), pets.end(), [&](const Pet &p) { return p.id != id; }),
                   pets.end());
    }
    void align() {
        for (auto &p : pets)
            p.placed = false;
        hidden = false;
    }
    void launch() {
        if (pets.empty()) put(Pick{});
        options.validate();
        hidden = false;
    }
};
} // namespace show
