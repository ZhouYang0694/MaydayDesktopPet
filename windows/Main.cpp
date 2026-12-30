#include "Application.hpp"

namespace win {
static fs::path mediaPath() {
    std::wstring path(32768, L'\0');
    auto length = GetModuleFileNameW(nullptr, path.data(), DWORD(path.size()));
    if (!length || length >= path.size()) throw std::runtime_error("No executable path");
    path.resize(length);
    return fs::path(path).parent_path() / L"media";
}
static fs::path settingsPath() {
    PWSTR dir = nullptr;
    fs::path path;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &dir)))
        path = fs::path(dir) / L"MaydayDesktop" / L"desktop.v1";
    if (dir) CoTaskMemFree(dir);
    return path;
}
static int run(HINSTANCE module) {
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES | ICC_BAR_CLASSES};
    if (!InitCommonControlsEx(&controls)) throw std::runtime_error("Common controls unavailable");
    auto icon = LoadIconW(module, MAKEINTRESOURCEW(101));
    if (!icon) throw std::runtime_error("Icon unavailable");
    Window::registerType(module, icon);
    App app(mediaPath(), settingsPath());
    app.start(icon);
    MSG msg{};
    for (;;) {
        int next = GetMessageW(&msg, nullptr, 0, 0);
        if (next <= 0) return next < 0 ? 1 : int(msg.wParam);
        auto active = GetAncestor(msg.hwnd, GA_ROOT);
        if (active && msg.message == WM_KEYDOWN) {
            if (active == app.gallery.handle && (msg.wParam == VK_LEFT || msg.wParam == VK_RIGHT)) {
                app.gallery.command(msg.wParam == VK_LEFT ? Previous : Next, 0);
                continue;
            }
            if (msg.wParam == VK_ESCAPE) {
                if (active == app.picker.handle &&
                    SendDlgItemMessageW(active, Variant, CB_GETDROPPEDSTATE, 0, 0)) {
                    SendDlgItemMessageW(active, Variant, CB_SHOWDROPDOWN, FALSE, 0);
                    continue;
                }
                if (active == app.picker.handle || active == app.options.handle ||
                    active == app.gallery.handle) {
                    SendMessageW(active, WM_CLOSE, 0, 0);
                    continue;
                }
            }
            if (msg.wParam == VK_TAB && (active == app.picker.handle || active == app.options.handle ||
                                         active == app.gallery.handle)) {
                HWND target = GetNextDlgTabItem(active, GetFocus(), GetKeyState(VK_SHIFT) < 0);
                if (target) SetFocus(target);
                continue;
            }
            if (msg.wParam == VK_RETURN && active == app.picker.handle && GetFocus() == item(active, List)) {
                app.picker.command(Apply, 0);
                continue;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}
} // namespace win

int WINAPI WinMain(HINSTANCE module, HINSTANCE, LPSTR, int) {
    HANDLE mutex = CreateMutexW(nullptr, FALSE, win::singleton);
    if (mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        auto first = FindWindowW(win::className, L"Mayday.Desktop.Host");
        if (first) PostMessageW(first, win::reopenEvent, 0, 0);
        CloseHandle(mutex);
        return 0;
    }
    HRESULT apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    int result = 1;
    try {
        if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok)
            throw std::runtime_error("Graphics unavailable");
        result = win::run(module);
    } catch (...) {
        MessageBoxW(nullptr, L"无法读取桌宠资源。请重新运行安装程序进行修复。", L"五月之约", MB_ICONERROR);
    }
    if (token) Gdiplus::GdiplusShutdown(token);
    if (SUCCEEDED(apartment)) CoUninitialize();
    if (mutex) CloseHandle(mutex);
    return result;
}
