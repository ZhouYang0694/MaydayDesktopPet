#include "Application.hpp"

namespace win {
void PetWindow::build(int id, HWND parent) {
    number = id;
    sample = parent != nullptr;
    if (sample)
        create(0, WS_CHILD | WS_VISIBLE | WS_TABSTOP, L"预览", 410, 240, parent, Preview);
    else
        create(WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE, WS_POPUP, L"桌宠", 100, 100);
}
void PetWindow::load(show::Pick p) {
    auto &o = app.desk.options;
    scene = std::make_unique<show::Scene>(app.library, p, o.stand);
    SetWindowTextW(handle, wide(p.label()).c_str());
    pressed = dragging = still = false;
    previous = now();
    if (sample) tick(previous, cursor(), true);
}
pos::Size PetWindow::goal(double factor) const {
    auto h = scene->desiredHeight() * app.desk.options.scale * .01 * factor;
    return {std::round(h * scene->aspect()), std::round(h)};
}
void PetWindow::place(pos::Box box) {
    auto &options = app.desk.options;
    auto style = GetWindowLongPtrW(handle, GWL_EXSTYLE);
    auto next = options.pass ? style | WS_EX_TRANSPARENT : style & ~LONG_PTR(WS_EX_TRANSPARENT);
    if (next != style) SetWindowLongPtrW(handle, GWL_EXSTYLE, next);
    SetWindowPos(handle, options.top ? HWND_TOPMOST : HWND_NOTOPMOST, int(box.x), int(-box.y - box.h),
                 int(box.w), int(box.h), SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    tick(now(), cursor(), true);
    ShowWindow(handle, app.desk.hidden ? SW_HIDE : SW_SHOWNOACTIVATE);
}
bool PetWindow::tick(double timestamp, POINT mouse, bool force) {
    if (!scene || !handle) return false;
    auto &o = app.desk.options;
    if (!force && ((o.quiet && still) || !visible())) return false;
    still = o.quiet;
    auto rc = sizeOf(handle);
    if (rc.right < 1 || rc.bottom < 1) return false;
    Viewport view(*scene, rc.right, rc.bottom);
    ScreenToClient(handle, &mouse);
    auto point = view.local(mouse.x, mouse.y);
    if ((sample && !PtInRect(&rc, mouse)) || (o.pass && !sample)) point = show::Command{}.mouse;
    bool active = scene->advance(timestamp - previous, {point, 1. / view.scale, pressed, dragging, o.quiet});
    previous = timestamp;
    image.resize(rc.right, rc.bottom);
    image.paint(*scene, !sample);
    if (sample)
        InvalidateRect(handle, nullptr, FALSE);
    else
        image.present(handle);
    return active;
}
LRESULT PetWindow::message(UINT event, WPARAM a, LPARAM b) {
    switch (event) {
        case WM_NCHITTEST:
            if (!sample && scene) {
                auto r = area(handle);
                Viewport v(*scene, r.right - r.left, r.bottom - r.top);
                if (app.desk.options.pass ||
                    !scene->contains(v.local(GET_X_LPARAM(b) - r.left, GET_Y_LPARAM(b) - r.top),
                                     2.2 / v.scale))
                    return HTTRANSPARENT;
                return HTCLIENT;
            }
            break;
        case WM_MOUSEACTIVATE:
            if (!sample) return MA_NOACTIVATE;
            break;
        case WM_LBUTTONDOWN:
            if (!scene) return 0;
            if (!sample && app.desk.options.pass) return 0;
            pressed = true;
            dragging = false;
            start = cursor();
            anchor = {GET_X_LPARAM(b), GET_Y_LPARAM(b)};
            if (!sample) {
                app.focused = number;
                auto r = area(handle);
                origin = {r.left, r.top};
                SetWindowPos(handle, HWND_TOP, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOMOVE);
            } else
                SetFocus(handle);
            SetCapture(handle);
            app.wake();
            return 0;
        case WM_MOUSEMOVE:
            if (pressed) {
                auto p = cursor();
                int x = p.x - start.x, y = p.y - start.y;
                if (!dragging &&
                    std::hypot(x, y) < 3. * density(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST)))
                    return 0;
                dragging = true;
                if (!sample)
                    SetWindowPos(handle, nullptr, origin.x + x, origin.y + y, 0, 0,
                                 SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
            }
            return 0;
        case WM_KEYDOWN:
            if (sample && scene && (a == VK_RETURN || a == VK_SPACE)) {
                scene->tap({scene->width() * .5, scene->height() * .5}, app.desk.options.quiet);
                tick(now(), cursor(), true);
                app.wake();
                return 0;
            }
            break;
        case WM_LBUTTONUP:
            if (pressed && scene) {
                bool moved = dragging;
                pressed = dragging = false;
                ReleaseCapture();
                if (moved) {
                    if (!sample) app.drop(*this);
                } else {
                    auto r = sizeOf(handle);
                    Viewport v(*scene, r.right, r.bottom);
                    scene->tap(v.local(anchor.x, anchor.y), app.desk.options.quiet);
                }
                tick(now(), cursor(), true);
                app.wake();
            }
            return 0;
        case WM_CAPTURECHANGED:
            pressed = dragging = false;
            return 0;
        case WM_RBUTTONUP:
            if (!sample) {
                app.focused = number;
                app.menu(number);
            }
            return 0;
        case WM_DPICHANGED:
            if (!sample && !dragging && visible()) PostMessageW(app.handle, WM_DISPLAYCHANGE, 0, 0);
            return 0;
        case WM_SIZE:
            if (sample && scene) tick(now(), cursor(), true);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            auto dc = BeginPaint(handle, &ps);
            if (sample) image.blit(dc);
            EndPaint(handle, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_CLOSE:
            if (!sample) PostMessageW(app.handle, choiceEvent, Remove, number);
            return 0;
    }
    return Window::message(event, a, b);
}
} // namespace win
