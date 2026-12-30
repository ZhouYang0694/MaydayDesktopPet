#pragma once
#include "Artwork.hpp"
namespace show {
enum class Model {
    Ball,
    Bun,
    Other,
    E07,
    H04,
    F03,
    F04,
    F05,
    F06,
    F08,
    F09,
    F10,
    F11,
    F12,
    F13,
    G01,
    G02,
    Stage
};
using M = Model;
inline Model identify(const std::string &id) {
    static const std::map<std::string, M> models = {
        {"F02", M::Ball}, {"G03", M::Bun}, {"E07", M::E07}, {"H04", M::H04}, {"F03", M::F03}, {"F04", M::F04},
        {"F05", M::F05},  {"F06", M::F06}, {"F08", M::F08}, {"F09", M::F09}, {"F10", M::F10}, {"F11", M::F11},
        {"F12", M::F12},  {"F13", M::F13}, {"G01", M::G01}, {"G02", M::G02}};
    auto key = models.find(id);
    return key == models.end() ? M::Stage : key->second;
}
inline bool orb(M m) {
    return m == M::Ball || (m >= M::F03 && m <= M::F13);
}
inline bool stayReal(M m) {
    return (m >= M::G01 && m <= M::G02) || m == M::Bun;
}
inline bool customTilt(M m) {
    return orb(m) || stayReal(m);
}
inline double stagger(int focus, int who) {
    return who == focus ? 0. : .115 + .111 * (std::abs(who - focus) - 1) + (who > focus ? .061 : 0.);
}
inline double duration(M model) {
    switch (model) {
        case M::Bun:
            return 3.24;
        case M::Ball:
            return .97;
        case M::E07:
            return 2.91;
        case M::H04:
            return 2.54;
        case M::G01:
            return 2.32;
        case M::G02:
            return 2.64;
        case M::F13:
            return 1.97;
        default:
            return orb(model) ? 1.57 : 2.28;
    }
}
} // namespace show
