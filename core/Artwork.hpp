#pragma once
#include "Geometry.hpp"
#include <iosfwd>
#ifdef MAYDAY_STUDIO
#include "../artwork/studio/Raster.hpp"
#endif
namespace show {
#ifndef MAYDAY_STUDIO
struct Texture {
    // The image payload stays in the archive until a scene selects this part.
    std::shared_ptr<std::ifstream> archive;
    std::streamoff offset = 0;
    uint32_t bytes = 0;
    std::weak_ptr<void> decoded;
    int width = 0, height = 0;
    std::vector<uint8_t> coverage;
};
using Bitmap = std::shared_ptr<Texture>;
struct Rect {
    Point origin;
    struct Size {
        double width = 0, height = 0;
    } size;
};
struct Sprite {
    Bitmap image;
    Rect rect;
    Point center() const {
        return {rect.origin.x + rect.size.width * .5, rect.origin.y + rect.size.height * .5};
    }
    explicit operator bool() const { return image != nullptr; }
};
#endif
struct Draw {
    Sprite sprite;
    Matrix matrix;
    double alpha = 1;
    std::string name;
};
using Score = std::vector<Draw>;
struct Art {
    std::map<std::string, Sprite> parts;
    int w = 0, h = 0;
    Sprite &operator[](const std::string &name) { return parts[name]; }
    const Sprite &get(const std::string &name) const {
        auto position = parts.find(name);
        if (position == parts.end()) throw std::runtime_error("Missing artwork layer: " + name);
        return position->second;
    }
};
struct Player {
    const Art &art;
    Score &out;
    Matrix origin = {};
    void operator()(const std::string &name, Matrix matrix = {}, double alpha = 1.) const {
        const auto &item = art.get(name);
        assert(item);
        out.push_back({item, origin * matrix, sat(alpha), name});
    }
};
} // namespace show
