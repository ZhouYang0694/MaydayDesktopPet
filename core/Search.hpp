#pragma once
#include "Catalog.hpp"
namespace show {
// Keep a single result per style. A match inside a story can bring its
// variant straight to the front without changing the saved cast.
struct Result {
    size_t index;
    int variant;
    int rank;
    const Style &style() const { return catalog().at(index); }
    Pick pick(const Desk &desk) const {
        Pick p = desk.memory(style().id);
        if (variant >= 0) p.variant = variant;
        p.normalize();
        return p;
    }
};
inline std::string foldText(std::string_view text) {
    std::string out;
    for (unsigned char ch : text) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') continue;
        out += char(ch >= 'A' && ch <= 'Z' ? ch + ('a' - 'A') : ch);
    }
    return out;
}
inline std::vector<Result> search(std::string_view term) {
    std::string q = foldText(term);
    std::vector<Result> results;
    auto match = [&](const std::string &s) { return foldText(s).find(q) != std::string::npos; };
    for (size_t i = 0; i < catalog().size(); i++) {
        auto &s = catalog()[i];
        if (q.empty()) {
            results.push_back({i, -1, 0});
            continue;
        }
        Result best{i, -1, 9};
        if (match(s.name)) best.rank = 0;
        if (match(s.section) || (q == "三好" && s.section == "好好好想见到你"))
            best.rank = std::min(best.rank, 3);
        for (int j = 0; j < int(s.cards.size()); j++) {
            auto &card = s.cards[j];
            int rank = match(card.title) || match(card.variant) ? 1
                       : match(card.tags)                       ? 2
                       : match(card.story) || match(card.hint)  ? 4
                                                                : 9;
            if (rank < best.rank) best = {i, j, rank};
        }
        if (best.rank < 9) results.push_back(best);
    }
    std::stable_sort(results.begin(), results.end(),
                     [](const Result &a, const Result &b) { return a.rank < b.rank; });
    return results;
}
} // namespace show
