#include "../windows/Application.hpp"
#include <iostream>
#include <cstdlib>
#define REQUIRE(x)                                                                                           \
    do {                                                                                                     \
        if (!(x)) {                                                                                          \
            std::cerr << "Check failed at " << __LINE__ << ": " #x "\n";                                     \
            std::exit(1);                                                                                    \
        }                                                                                                    \
    } while (false)
using namespace win;

// Runs on the Windows build runner, with no access to a user's settings.
static void desktop(HINSTANCE module) {
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES | ICC_BAR_CLASSES};
    REQUIRE(InitCommonControlsEx(&controls));
    auto icon = LoadIconW(module, MAKEINTRESOURCEW(101));
    REQUIRE(icon);
    Window::registerType(module, icon);
    App app(fs::current_path() / L"media", {});
    app.start(icon);
    REQUIRE(app.pets.size() == 1 && app.pets.at(1)->scene->selection().card().key == "pink");
    auto &pet = *app.pets.at(1);
    auto rc = sizeOf(pet.handle);
    REQUIRE(rc.right > 0 && rc.bottom > 0);
    LPARAM point = MAKELPARAM(rc.right / 2, rc.bottom / 2);
    SendMessageW(pet.handle, WM_LBUTTONDOWN, MK_LBUTTON, point);
    SendMessageW(pet.handle, WM_LBUTTONUP, 0, point);
    REQUIRE(!pet.pressed && pet.scene->age() < .25);
    app.handleAction(Swap, 1);
    REQUIRE(app.picker.visible() && app.picker.sample.scene);
    for (const auto &p : show::album()) {
        app.picker.choice = p;
        app.picker.redraw();
        auto &scene = *app.picker.sample.scene;
        REQUIRE(scene.selection().card().key == p.card().key);
        scene.tap({scene.width() * .55, scene.height() * .56});
        for (int frame = 0; frame < 96; frame++) {
            scene.advance(1. / 30.);
            if (frame % 18) continue;
            const int w = 640, h = 320;
            g::Bitmap target(w, h, PixelFormat32bppPARGB);
            {
                g::Graphics graphics(&target);
                graphics.Clear(g::Color(0, 0, 0, 0));
                render(graphics, scene, w, h);
                REQUIRE(graphics.GetLastStatus() == g::Ok);
            }
            g::Rect area(0, 0, w, h);
            g::BitmapData data{};
            REQUIRE(target.LockBits(&area, g::ImageLockModeRead, PixelFormat32bppPARGB, &data) == g::Ok);
            int opaque = 0;
            for (int row = 0; row < h; row += 4) {
                auto pixels = static_cast<const uint8_t *>(data.Scan0) + row * data.Stride;
                for (int col = 0; col < w; col += 4)
                    opaque += pixels[col * 4 + 3] > 180;
            }
            target.UnlockBits(&data);
            REQUIRE(opaque > 75);
        }
        app.gallery.open(show::page(p));
        REQUIRE(app.gallery.page && app.gallery.page->GetWidth() == 1440 &&
                app.gallery.page->GetHeight() == 720);
        app.gallery.close();
        std::cout << p.card().key << " " << std::flush;
    }
    app.picker.close();
    REQUIRE(!app.picker.sample.scene);
    app.handleAction(Add, 0);
    app.picker.choice = show::Pick::standard("garden");
    app.picker.redraw();
    app.picker.command(Apply, 0);
    REQUIRE(app.pets.size() == 2);
    app.handleAction(Toggle, 1);
    REQUIRE(app.desk.hidden);
    app.handleAction(Toggle, 1);
    REQUIRE(!app.desk.hidden);
    app.handleAction(JustThis, 2);
    REQUIRE(app.pets.size() == 1 && app.pets.at(2)->scene);
    app.handleAction(Settings, 2);
    REQUIRE(app.options.visible());
    app.options.close();
    std::cout << "\nAll 39 GDI+ performances, gallery, picker and desktop actions passed.\n";
}
int main() {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    REQUIRE(SUCCEEDED(hr));
    g::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    REQUIRE(g::GdiplusStartup(&token, &input, nullptr) == g::Ok);
    desktop(GetModuleHandleW(nullptr));
    g::GdiplusShutdown(token);
    CoUninitialize();
}
