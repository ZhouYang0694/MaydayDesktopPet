#pragma once
#include "Surface.hpp"
#include "../core/Search.hpp"

namespace win {
inline constexpr wchar_t className[] = L"Mayday.Desktop.Main";
inline constexpr wchar_t singleton[] = L"Local\\Mayday.Desktop.1";
inline constexpr UINT trayEvent = WM_APP + 12, choiceEvent = WM_APP + 13, reopenEvent = WM_APP + 14;
enum Action : int {
    Swap = 101,
    Add,
    Card,
    Toggle,
    Settings,
    Quit,
    JustThis,
    Remove,
    Align,
    List = 201,
    Preview,
    Variant,
    Cancel,
    Apply,
    Details,
    Previous,
    Next,
    Source,
    Scale,
    ScaleValue,
    Above,
    Pass,
    Pause,
    Stand,
    Done,
    Title,
    Hint,
    Page,
    Lookup,
    Member = 301,
    MenuPet = 1000
};
inline HWND item(HWND parent, int id) {
    return GetDlgItem(parent, id);
}
inline void title(HWND parent, int id, const std::wstring &name) {
    SetDlgItemTextW(parent, id, name.c_str());
}
inline bool checked(HWND parent, int id) {
    return IsDlgButtonChecked(parent, id) == BST_CHECKED;
}
inline void check(HWND parent, int id, bool on) {
    CheckDlgButton(parent, id, on ? BST_CHECKED : BST_UNCHECKED);
}
inline int scaled(double value, double factor) {
    return int(std::lround(value * factor));
}
inline RECT sizeOf(HWND window) {
    RECT r{};
    GetClientRect(window, &r);
    return r;
}

struct Window {
    HWND handle = nullptr;
    virtual ~Window() { destroy(); }
    Window() = default;
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;
    void destroy() {
        if (handle) {
            SetWindowLongPtrW(handle, GWLP_USERDATA, 0);
            DestroyWindow(handle);
            handle = nullptr;
        }
    }
    virtual LRESULT message(UINT event, WPARAM a, LPARAM b) { return DefWindowProcW(handle, event, a, b); }
    static LRESULT CALLBACK callback(HWND hwnd, UINT event, WPARAM a, LPARAM b) {
        auto self = reinterpret_cast<Window *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (event == WM_NCCREATE) {
            self = static_cast<Window *>(reinterpret_cast<CREATESTRUCTW *>(b)->lpCreateParams);
            self->handle = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, LONG_PTR(self));
        }
        if (!self) return DefWindowProcW(hwnd, event, a, b);
        if (event == WM_NCDESTROY) {
            self->handle = nullptr;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            return DefWindowProcW(hwnd, event, a, b);
        }
        try {
            return self->message(event, a, b);
        } catch (...) {
            static bool error = false;
            if (!error) {
                error = true;
                MessageBoxW(nullptr, L"无法载入窗口或图像。请重新运行安装程序进行修复。", L"五月之约",
                            MB_ICONERROR);
                PostQuitMessage(1);
            }
            return 0;
        }
    }
    void create(DWORD extra, DWORD style, const wchar_t *caption, int w, int h, HWND owner = nullptr,
                int id = 0) {
        if (!CreateWindowExW(extra, className, caption, style, 0, 0, w, h, owner,
                             reinterpret_cast<HMENU>(INT_PTR(id)), GetModuleHandleW(nullptr), this))
            throw std::runtime_error("Window creation failed");
    }
    bool visible() const { return handle && IsWindowVisible(handle); }
    static void registerType(HINSTANCE module, HICON icon) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof wc;
        wc.lpfnWndProc = callback;
        wc.hInstance = module;
        wc.hIcon = wc.hIconSm = icon;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = className;
        if (!RegisterClassExW(&wc)) throw std::runtime_error("Class registration failed");
    }
};

struct App;
struct PetWindow : Window {
    App &app;
    int number = 0;
    bool sample = false, pressed = false, dragging = false, still = false;
    POINT anchor{}, start{}, origin{};
    double previous = 0.;
    std::unique_ptr<show::Scene> scene;
    Surface image;
    explicit PetWindow(App &host) : app(host) {}
    void build(int id, HWND parent = nullptr);
    void load(show::Pick p);
    pos::Size goal(double factor) const;
    void place(pos::Box box);
    bool tick(double timestamp, POINT mouse, bool force = false);
    LRESULT message(UINT event, WPARAM a, LPARAM b) override;
};

struct Panel : Window {
    App &app;
    double factor = 1;
    int width = 0, height = 0;
    HFONT font = nullptr, heading = nullptr;
    HBRUSH background = CreateSolidBrush(RGB(250, 250, 252));
    struct Control {
        HWND window;
        int x, y, w, h;
        bool large;
    };
    std::vector<Control> controls;
    explicit Panel(App &host) : app(host) {}
    ~Panel() override;
    void make(const wchar_t *name, int w, int h);
    HWND add(const wchar_t *type, const wchar_t *label, DWORD style, int id, int x, int y, int w, int h,
             bool large = false);
    HWND button(const wchar_t *label, int id, int x, int y, int w, int h = 30, DWORD style = BS_PUSHBUTTON);
    void move(HWND child, int x, int y, int w, int h);
    void size(double dpi, const RECT *location = nullptr);
    void present();
    virtual void close();
    virtual void command(int id, int code) {}
    virtual void resize() {}
    virtual void draw(HDC dc) {}
    virtual void row(DRAWITEMSTRUCT &info) {}
    LRESULT message(UINT event, WPARAM a, LPARAM b) override;
};
struct Picker : Panel {
    show::Pick choice;
    int target = 0;
    PetWindow sample;
    std::vector<std::unique_ptr<g::Bitmap>> thumbs;
    std::vector<show::Result> results;
    bool resetting = false;
    void filter();
    explicit Picker(App &host) : Panel(host), sample(host) {}
    void open(int id);
    void redraw();
    void resize() override;
    void row(DRAWITEMSTRUCT &info) override;
    void close() override;
    void command(int id, int code) override;
};
struct Gallery : Panel {
    using Panel::Panel;
    int index = 0;
    std::unique_ptr<g::Bitmap> page;
    void open(int number);
    void draw(HDC dc) override;
    void command(int id, int code) override;
    void close() override;
};
struct Options : Panel {
    using Panel::Panel;
    void open();
    void command(int id, int code) override;
};
struct App : Window {
    fs::path media, profile;
    show::Desk desk;
    show::Library library;
    Picker picker;
    Gallery gallery;
    Options options;
    std::map<int, std::unique_ptr<PetWindow>> pets;
    NOTIFYICONDATAW tray{};
    UINT taskbar = RegisterWindowMessageW(L"TaskbarCreated");
    int focused = 0, interval = 0;
    bool standing = false, added = false;
    App(fs::path data, fs::path config)
        : media(std::move(data)), profile(std::move(config)), library(media, decode), picker(*this),
          gallery(*this), options(*this) {}
    ~App() override;
    void start(HICON icon);
    void save();
    void layout();
    void drop(PetWindow &pet);
    void menu(int number);
    void handleAction(int action, int number);
    void schedule(int ms);
    void wake() { schedule(16); }
    void tick();
    void notify();
    LRESULT message(UINT event, WPARAM a, LPARAM b) override;
};
} // namespace win
