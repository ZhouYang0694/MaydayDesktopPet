#pragma once
#include "Rig.hpp"
#include <filesystem>
#include <fstream>
#include <limits>

// Small, versioned, little-endian archive. Each body part occurs once, along
// with its local bounds and a 1-bit silhouette for click-through hit testing.
namespace show {
constexpr uint32_t signature = 0x3144594d; // MYD1
constexpr uint32_t maxTextureSide = 2048;
constexpr uint32_t maxLayersPerRig = 256;
inline int coverageSize(double length) {
    return std::max(4, int(std::ceil(length * .61)));
}
static_assert(sizeof(double) == 8 && std::numeric_limits<double>::is_iec559);
template <class Archive> void faceData(Archive &a, Face &f) {
    a.text(f.prefix);
    for (auto &p : f.eye) {
        a.real(p.x);
        a.real(p.y);
    }
    a.real(f.lip.x);
    a.real(f.lip.y);
    for (auto &w : f.width)
        a.real(w);
    a.real(f.lipW);
    a.real(f.angle);
    a.real(f.lipSlope);
    a.real(f.motion);
    a.real(f.vertical);
    a.flag(f.coveredL);
    a.flag(f.coveredR);
    a.flag(f.closed);
    a.flag(f.mouthOnly);
    a.flag(f.shutL);
    a.flag(f.shutR);
    a.flag(f.clay);
    a.color(f.dark);
}
#ifndef MAYDAY_STUDIO
using Decode = std::function<std::shared_ptr<void>(const uint8_t *, size_t)>;
class Reader {
    std::shared_ptr<std::ifstream> archive;
    std::ifstream &in;
    std::streamoff end = 0;

  public:
    explicit Reader(const std::filesystem::path &path)
        : archive(std::make_shared<std::ifstream>(path, std::ios::binary | std::ios::ate)), in(*archive) {
        if (!in) throw std::runtime_error("Missing artwork");
        in.exceptions(std::ios::failbit | std::ios::badbit);
        end = in.tellg();
        in.seekg(0);
    }
    template <class T> T read() {
        T x{};
        in.read(reinterpret_cast<char *>(&x), sizeof x);
        return x;
    }
    void require(bool ok) const {
        if (!ok) throw std::runtime_error("Invalid artwork");
    }
    void flag(bool &b) { b = read<uint8_t>() != 0; }
    void color(unsigned &c) { c = read<uint32_t>(); }
    void real(double &d) {
        d = read<double>();
        require(std::isfinite(d) && std::abs(d) < 65536);
    }
    uint32_t count(uint32_t limit) {
        auto i = read<uint32_t>();
        require(i <= limit);
        return i;
    }
    void text(std::string &s) {
        s.resize(count(128));
        in.read(s.data(), s.size());
    }
    void bytes(std::vector<uint8_t> &v, size_t n) {
        v.resize(n);
        in.read(reinterpret_cast<char *>(v.data()), n);
    }
    std::shared_ptr<const Rig> load(const std::string &code) {
        auto rig = std::make_shared<Rig>();
        auto &a = rig->art;
        std::string key;
        require(read<uint32_t>() == signature);
        text(key);
        require(key == code);
        rig->model = identify(code);
        require(rig->model != Model::Other);
        a.w = count(4096);
        a.h = count(4096);
        require(a.w && a.h);
        rig->faces.resize(count(5));
        for (auto &f : rig->faces)
            faceData(*this, f);
        auto n = count(maxLayersPerRig);
        require(n > 0);
        for (uint32_t i = 0; i < n; i++) {
            text(key);
            require(!key.empty() && !a.parts.count(key));
            Sprite &s = a[key];
            auto &r = s.rect;
            real(r.origin.x);
            real(r.origin.y);
            real(r.size.width);
            real(r.size.height);
            require(r.size.width > 0 && r.size.height > 0);
            auto data = std::make_shared<Texture>();
            data->width = count(maxTextureSide);
            data->height = count(maxTextureSide);
            require(data->width && data->height);
            bytes(data->coverage, (size_t(data->width) * data->height + 7) / 8);
            data->bytes = count(16 * 1024 * 1024);
            data->archive = archive;
            data->offset = in.tellg();
            require(data->bytes > 24 && data->offset >= 0 && data->bytes <= end - data->offset);
            uint8_t header[24];
            in.read(reinterpret_cast<char *>(header), sizeof header);
            require(std::memcmp(header, "\x89PNG\r\n\x1a\n", 8) == 0);
            in.seekg(data->offset + data->bytes);
            auto dimension = [&](int offset) {
                const auto *b = header + offset;
                return (uint32_t(b[0]) << 24) | (uint32_t(b[1]) << 16) | (uint32_t(b[2]) << 8) |
                       uint32_t(b[3]);
            };
            require(data->width == coverageSize(r.size.width) && data->height == coverageSize(r.size.height));
            require(dimension(16) > 0 && dimension(16) <= maxTextureSide && dimension(20) > 0 &&
                    dimension(20) <= maxTextureSide);
            s.image = std::move(data);
        }
        return rig;
    }
};
// Live scenes pin only their own cast and props. Other windows can reuse them.
class Library {
    std::filesystem::path folder;
    Decode decode;
    std::map<std::string, std::weak_ptr<const Rig>> cache;

  public:
    Library(std::filesystem::path root, Decode decoder)
        : folder(std::move(root)), decode(std::move(decoder)) {}
    std::shared_ptr<void> resolve(Texture &texture) const {
        if (auto live = texture.decoded.lock()) return live;
        // Scene construction and rendering share one UI thread. A live
        // scene has already resolved even its initially hidden expressions.
        // No file reads, frame decoding or allocations are needed on a tap.
        std::vector<uint8_t> encoded(texture.bytes);
        auto &file = *texture.archive;
        file.seekg(texture.offset);
        file.read(reinterpret_cast<char *>(encoded.data()), encoded.size());
        auto pixels = decode(encoded.data(), encoded.size());
        if (!pixels) throw std::runtime_error("Cannot decode drawing");
        texture.decoded = pixels;
        return pixels;
    }
    std::shared_ptr<const Rig> get(const std::string &id) {
        if (auto a = cache[id].lock()) return a;
        auto a = Reader(folder / (id + ".pet")).load(id);
        cache[id] = a;
        return a;
    }
};
inline bool hit(const Draw &d, Point p, double pad) {
    if (d.alpha < .17 || !d.sprite.image) return false;
    auto &t = *d.sprite.image;
    const auto &a = d.matrix;
    auto &r = d.sprite.rect;
    double det = a.a * a.d - a.b * a.c;
    if (std::abs(det) < 1e-7) return false;
    auto x = p.x - a.tx, y = p.y - a.ty;
    double kx = t.width / r.size.width, ky = t.height / r.size.height;
    double u = ((a.d * x - a.c * y) / det - r.origin.x) * kx,
           v = ((a.a * y - a.b * x) / det - r.origin.y) * ky;
    double dx = pad * kx * std::hypot(a.d, a.c) / std::abs(det);
    double dy = pad * ky * std::hypot(a.b, a.a) / std::abs(det);
    if (u < -dx || v < -dy || u >= t.width + dx || v >= t.height + dy) return false;
    int x0 = std::max(0, int(std::floor(u - dx))), x1 = std::min(t.width - 1, int(std::floor(u + dx)));
    int y0 = std::max(0, int(std::floor(v - dy))), y1 = std::min(t.height - 1, int(std::floor(v + dy)));
    for (int row = y0; row <= y1; row++)
        for (int col = x0; col <= x1; col++) {
            auto i = row * t.width + col;
            if (t.coverage[i >> 3] & (1 << (i & 7))) return true;
        }
    return false;
}
#endif
} // namespace show
