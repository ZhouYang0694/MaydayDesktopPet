#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define UNICODE
#define _UNICODE
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shellscalingapi.h>
#include <commctrl.h>
#include <chrono>
#include "../core/Scene.hpp"
#include "../core/State.hpp"
#include "../core/Placement.hpp"

namespace win {
namespace fs = std::filesystem;
namespace g = Gdiplus;
namespace pos = show::place;
using Seconds = std::chrono::duration<double>;
inline double now() {
    return Seconds(std::chrono::steady_clock::now().time_since_epoch()).count();
}
inline std::wstring wide(const std::string &s) {
    if (s.empty()) return {};
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), nullptr, 0);
    if (!count) return {};
    std::wstring out(count, L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), out.data(), count);
    return out;
}
inline pos::Box workArea(HMONITOR monitor) {
    MONITORINFO m{sizeof(m)};
    if (!GetMonitorInfoW(monitor, &m)) SystemParametersInfoW(SPI_GETWORKAREA, 0, &m.rcWork, 0);
    auto r = m.rcWork;
    return {double(r.left), -double(r.bottom), double(r.right - r.left), double(r.bottom - r.top)};
}
inline HMONITOR home() {
    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}
inline HMONITOR monitorAt(show::Point p) {
    return MonitorFromPoint({LONG(std::lround(p.x)), LONG(std::lround(-p.y)) - 1}, MONITOR_DEFAULTTONEAREST);
}
inline double density(HMONITOR screen) {
    UINT x = 96, y = 96;
    if (FAILED(GetDpiForMonitor(screen, MDT_EFFECTIVE_DPI, &x, &y))) x = 96;
    return std::max(1., x / 96.);
}
inline RECT area(HWND w) {
    RECT r{};
    GetWindowRect(w, &r);
    return r;
}
inline POINT cursor() {
    POINT p{};
    GetCursorPos(&p);
    return p;
}
inline std::shared_ptr<void> decode(const uint8_t *data, size_t count) {
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, count);
    if (!mem) return {};
    auto storage = GlobalLock(mem);
    if (!storage) {
        GlobalFree(mem);
        return {};
    }
    std::memcpy(storage, data, count);
    GlobalUnlock(mem);
    IStream *stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream))) {
        GlobalFree(mem);
        return {};
    }
    std::unique_ptr<IStream, void (*)(IStream *)> source(stream, [](IStream *s) { s->Release(); });
    g::Bitmap encoded(stream, FALSE);
    if (encoded.GetLastStatus() != g::Ok || encoded.GetWidth() > 2048 || encoded.GetHeight() > 2048)
        return {};
    auto image = std::make_shared<g::Bitmap>(encoded.GetWidth(), encoded.GetHeight(), PixelFormat32bppPARGB);
    g::Graphics canvas(image.get());
    canvas.SetCompositingMode(g::CompositingModeSourceCopy);
    if (canvas.DrawImage(&encoded, 0, 0, INT(encoded.GetWidth()), INT(encoded.GetHeight())) != g::Ok)
        return {};
    return image;
}
struct Viewport {
    double scale, x, y;
    Viewport(const show::Scene &scene, double width, double height) {
        scale = std::max(.0001, std::min(width / scene.width(), height / scene.height()));
        x = (width - scene.width() * scale) * .5;
        y = (height - scene.height() * scale) * .5;
    }
    show::Point local(double u, double v) const { return {(u - x) / scale, (v - y) / scale}; }
};
inline void render(g::Graphics &canvas, const show::Scene &scene, int w, int h) {
    Viewport view(scene, w, h);
    auto s = view.scale;
    canvas.SetPageUnit(g::UnitPixel);
    canvas.SetInterpolationMode(g::InterpolationModeHighQualityBilinear);
    canvas.SetPixelOffsetMode(g::PixelOffsetModeHalf);
    canvas.SetCompositingMode(g::CompositingModeSourceOver);
    g::ImageAttributes normal;
    normal.SetWrapMode(g::WrapModeTileFlipXY);
    for (auto &d : scene.layers()) {
        if (d.alpha < .001) continue;
        auto bitmap = static_cast<g::Bitmap *>(scene.pixels(d.sprite));
        auto m = d.matrix;
        auto r = d.sprite.rect;
        auto start = m(r.origin);
        g::Matrix transform(float(s * m.a), float(s * m.b), float(s * m.c), float(s * m.d),
                            float(s * start.x + view.x), float(s * start.y + view.y));
        canvas.SetTransform(&transform);
        auto bounds = g::RectF(0, 0, float(r.size.width), float(r.size.height));
        auto draw = [&](g::ImageAttributes &attr) {
            canvas.DrawImage(bitmap, bounds, 0.f, 0.f, float(bitmap->GetWidth()), float(bitmap->GetHeight()),
                             g::UnitPixel, &attr);
        };
        if (d.alpha > .9995)
            draw(normal);
        else {
            g::ColorMatrix mix{};
            for (int i = 0; i < 5; i++)
                mix.m[i][i] = 1.f;
            mix.m[3][3] = float(d.alpha);
            g::ImageAttributes attr;
            attr.SetWrapMode(g::WrapModeTileFlipXY);
            attr.SetColorMatrix(&mix);
            draw(attr);
        }
    }
    canvas.ResetTransform();
}
// One persistent top-down DIB per visible window. GDI+ paints premultiplied
// pixels into it and DWM composites it with the desktop without a colour key.
class Surface {
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ original = nullptr;
    BYTE *pixels = nullptr;
    std::unique_ptr<g::Bitmap> bitmap;
    int width = 0, height = 0;
    void release() {
        bitmap.reset();
        if (dc && original) SelectObject(dc, original);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
        dc = nullptr;
        dib = nullptr;
        original = nullptr;
        pixels = nullptr;
        width = height = 0;
    }

  public:
    Surface() = default;
    Surface(const Surface &) = delete;
    Surface &operator=(const Surface &) = delete;
    ~Surface() { release(); }
    void resize(int w, int h) {
        if (w == width && height == h && bitmap) return;
        release();
        if (w <= 0 || h <= 0) return;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        dc = CreateCompatibleDC(nullptr);
        void *raw = nullptr;
        dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &raw, nullptr, 0);
        if (!dc || !dib || !raw) throw std::runtime_error("DIB unavailable");
        pixels = static_cast<BYTE *>(raw);
        original = SelectObject(dc, dib);
        bitmap = std::make_unique<g::Bitmap>(w, h, w * 4, PixelFormat32bppPARGB, pixels);
        if (bitmap->GetLastStatus() != g::Ok) throw std::runtime_error("Invalid bitmap");
        width = w;
        height = h;
    }
    void paint(const show::Scene &scene, bool transparent = true) {
        if (!bitmap) return;
        g::Graphics g2(bitmap.get());
        g2.Clear(transparent ? g::Color(0, 0, 0, 0) : g::Color(255, 250, 250, 252));
        render(g2, scene, width, height);
    }
    void present(HWND window) {
        if (!bitmap) return;
        auto r = area(window);
        POINT p{r.left, r.top}, origin{};
        SIZE size{width, height};
        BLENDFUNCTION alpha{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(window, nullptr, &p, &size, dc, &origin, 0, &alpha, ULW_ALPHA);
    }
    void blit(HDC target) const {
        if (dc) BitBlt(target, 0, 0, width, height, dc, 0, 0, SRCCOPY);
    }
};
} // namespace win
