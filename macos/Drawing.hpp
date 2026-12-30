#pragma once
#import <AppKit/AppKit.h>
#import <ImageIO/ImageIO.h>
#include "../core/Scene.hpp"
namespace cocoa {
inline NSString *text(const std::string &s) {
    return [NSString stringWithUTF8String:s.c_str()];
}
inline std::shared_ptr<void> decode(const uint8_t *bytes, size_t size) {
    auto data = CFDataCreate(nullptr, bytes, size);
    if (!data) return {};
    auto src = CGImageSourceCreateWithData(data, nullptr);
    CFRelease(data);
    if (!src) return {};
    auto opts = @{(__bridge NSString *)kCGImageSourceShouldCacheImmediately : @YES};
    auto image = CGImageSourceCreateImageAtIndex(src, 0, (__bridge CFDictionaryRef)opts);
    CFRelease(src);
    if (!image) return {};
    return {image, [](void *v) { CGImageRelease((CGImageRef)v); }};
}
inline std::shared_ptr<CGContext> canvas(int width, int height) {
    auto space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto c = CGBitmapContextCreate(nullptr, width, height, 8, 0, space, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    if (!c) throw std::runtime_error("Failed to allocate bitmap");
    CGContextSetInterpolationQuality(c, kCGInterpolationHigh);
    return {c, CGContextRelease};
}
inline void paint(CGContextRef c, const show::Scene &scene, CGRect box) {
    CGContextSaveGState(c);
    double s = std::min(box.size.width / scene.width(), box.size.height / scene.height());
    CGContextTranslateCTM(c, CGRectGetMidX(box) - scene.width() * s * .5,
                          CGRectGetMidY(box) + scene.height() * s * .5);
    CGContextScaleCTM(c, s, -s);
    for (auto &draw : scene.layers()) {
        if (draw.alpha < .001) continue;
        CGContextSaveGState(c);
        auto m = draw.matrix;
        auto r = draw.sprite.rect;
        CGContextConcatCTM(c, CGAffineTransformMake(m.a, m.b, m.c, m.d, m.tx, m.ty));
        CGContextTranslateCTM(c, r.origin.x, r.origin.y + r.size.height);
        CGContextScaleCTM(c, 1, -1);
        CGContextSetAlpha(c, draw.alpha);
        CGContextDrawImage(c, CGRectMake(0, 0, r.size.width, r.size.height),
                           static_cast<CGImageRef>(scene.pixels(draw.sprite)));
        CGContextRestoreGState(c);
    }
    CGContextRestoreGState(c);
}
inline void save(CGContextRef ctx, const std::filesystem::path &path) {
    auto url = [NSURL fileURLWithPath:@(path.c_str())];
    auto dest = CGImageDestinationCreateWithURL((__bridge CFURLRef)url, CFSTR("public.png"), 1, nullptr);
    if (!dest) throw std::runtime_error("Failed to create destination " + path.string());
    auto frame = CGBitmapContextCreateImage(ctx);
    CGImageDestinationAddImage(dest, frame, nullptr);
    bool ok = CGImageDestinationFinalize(dest);
    CGImageRelease(frame);
    CFRelease(dest);
    if (!ok) throw std::runtime_error("PNG export failed");
}
} // namespace cocoa
