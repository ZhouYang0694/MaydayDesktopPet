#import <AppKit/AppKit.h>
#define MAYDAY_STUDIO
#include "Characters.hpp"
#include "../../core/Pack.hpp"
#include "Materials.hpp"
#include <iostream>
#include <set>
#include "Workshop.hpp"

using namespace show;

struct Writer {
    std::ofstream out;
    explicit Writer(const std::filesystem::path &path) : out(path, std::ios::binary) {
        out.exceptions(std::ios::failbit | std::ios::badbit);
    }
    void bytes(const void *p, size_t size) { out.write((const char *)p, size); }
    void u32(uint32_t n) { bytes(&n, sizeof n); }
    void real(double d) { bytes(&d, sizeof d); }
    void flag(bool b) {
        uint8_t n = b;
        bytes(&n, 1);
    }
    void color(unsigned n) { u32(n); }
    void text(const std::string &s) {
        u32((uint32_t)s.size());
        bytes(s.data(), s.size());
    }
    void layer(const std::string &name, const Sprite &s) {
        if (!s.image) throw std::runtime_error(name + ": missing pixels");
        if (CGImageGetWidth(s.image.get()) > maxTextureSide ||
            CGImageGetHeight(s.image.get()) > maxTextureSide)
            throw std::runtime_error(name + ": texture exceeds the desktop reader limit");
        text(name);
        auto r = s.rect;
        real(r.origin.x);
        real(r.origin.y);
        real(r.size.width);
        real(r.size.height);
        int w = coverageSize(r.size.width), h = coverageSize(r.size.height);
        std::vector<uint8_t> mask(w * h), bits((w * h + 7) / 8);
        auto ctx = CGBitmapContextCreate(mask.data(), w, h, 8, w, nullptr, kCGImageAlphaOnly);
        if (!ctx) throw std::runtime_error("mask allocation failed");
        CGContextSetInterpolationQuality(ctx, kCGInterpolationHigh);
        CGContextDrawImage(ctx, CGRectMake(0, 0, w, h), s.image.get());
        CGContextRelease(ctx);
        for (int i = 0; i < w * h; i++)
            if (mask[i] > 48) bits[i >> 3] |= uint8_t(1 << (i & 7));
        u32(w);
        u32(h);
        bytes(bits.data(), bits.size());
        NSMutableData *png = [NSMutableData data];
        auto dest =
            CGImageDestinationCreateWithData((__bridge CFMutableDataRef)png, CFSTR("public.png"), 1, nullptr);
        // Keep detail on hand-held objects, without a screen-sized texture for each background.
        const double density = r.size.width > 465 || r.size.height > 465 ? 1.23 : 1.68;
        const int iw = std::ceil(r.size.width * density), ih = std::ceil(r.size.height * density);
        Bitmap ready = s.image;
        if (CGImageGetWidth(ready.get()) > size_t(iw) * 1.12) {
            auto surface =
                CGBitmapContextCreate(nullptr, iw, ih, 8, 0, colors(), kCGImageAlphaPremultipliedLast);
            CGContextSetInterpolationQuality(surface, kCGInterpolationHigh);
            CGContextDrawImage(surface, CGRectMake(0, 0, iw, ih), ready.get());
            ready = owned(CGBitmapContextCreateImage(surface));
            CGContextRelease(surface);
        }
        CGImageDestinationAddImage(dest, ready.get(), nullptr);
        bool ok = CGImageDestinationFinalize(dest);
        CFRelease(dest);
        if (!ok) throw std::runtime_error("PNG encoder error");
        u32((uint32_t)png.length);
        bytes(png.bytes, png.length);
    }
    void save(const std::string &id, Rig &rig) {
        u32(signature);
        text(id);
        u32(rig.art.w);
        u32(rig.art.h);
        u32((uint32_t)rig.faces.size());
        for (auto &f : rig.faces)
            faceData(*this, f);
        if (rig.art.parts.size() > maxLayersPerRig) throw std::runtime_error(id + ": too many layers");
        u32((uint32_t)rig.art.parts.size());
        for (const auto &part : rig.art.parts)
            @autoreleasepool {
                layer(part.first, part.second);
            }
        out.close();
    }
};

static Bitmap inputImage(const char *file) {
    NSURL *url = [NSURL fileURLWithPath:@(file)];
    auto src = CGImageSourceCreateWithURL((__bridge CFURLRef)url, nullptr);
    if (!src) throw std::runtime_error(file);
    auto img = owned(CGImageSourceCreateImageAtIndex(src, 0, nullptr));
    CFRelease(src);
    if (!img) throw std::runtime_error(file);
    return img;
}

int main(int argc, const char **argv) {
    @autoreleasepool {
        if (argc < 3) return 2;
        std::filesystem::path target(argv[1]);
        std::filesystem::create_directories(target);
        for (int i = 2; i < argc; i++)
            @autoreleasepool {
                std::string id = std::filesystem::path(argv[i]).stem().string();
                Rig part(identify(id));
                if (part.model == M::Other) throw std::runtime_error("Unknown drawing " + id);
                auto original = id == "blue" ? Bitmap{} : inputImage(argv[i]);
                Raster r = original ? Raster(original.get()) : Raster(644, 800);
                if (part.model == M::Stage) {
                    studio::Workshop(part.art, r).make(id);
                } else {
                    prepareMaterial(r, part.model);
                    part.build(r);
                    Score s;
                    part.perform(Acting(part.model), {part.art, s});
                    if (s.empty()) throw std::runtime_error(id + " is empty");
                    // Cut masks and helper limbs used only during illustration
                    // do not need to travel with the persistently animated layers.
                    std::set<std::string> visible;
                    for (auto &layer : s)
                        visible.insert(layer.name);
                    auto &parts = part.art.parts;
                    for (auto it = parts.begin(); it != parts.end();) {
                        if (!visible.count(it->first))
                            it = parts.erase(it);
                        else
                            ++it;
                    }
                }
                std::cout << id << " " << part.art.parts.size() << " layers" << std::endl;
                Writer(target / (id + ".pet")).save(id, part);
            }
    }
}
