#include "Application.hpp"

namespace win {
App::~App() {
    if (added) Shell_NotifyIconW(NIM_DELETE, &tray);
    if (handle) {
        KillTimer(handle, 1);
        KillTimer(handle, 2);
    }
}
void App::start(HICON icon) {
    std::string bytes;
    if (!profile.empty()) {
        std::ifstream file(profile, std::ios::binary | std::ios::ate);
        if (file && file.tellg() > 0 && file.tellg() <= 1024 * 1024) {
            bytes.resize(size_t(file.tellg()));
            file.seekg(0);
            if (!file.read(bytes.data(), bytes.size())) bytes.clear();
        }
    }
    desk = show::restore(bytes);
    focused = desk.pets.front().id;
    create(WS_EX_TOOLWINDOW, WS_POPUP, L"Mayday.Desktop.Host", 0, 0);
    tray.cbSize = sizeof(tray);
    tray.hWnd = handle;
    tray.uID = 1;
    tray.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
    tray.uCallbackMessage = trayEvent;
    tray.hIcon = icon;
    lstrcpynW(tray.szTip, L"五月之约", int(std::size(tray.szTip)));
    notify();
    layout();
    save();
}
void App::notify() {
    added = Shell_NotifyIconW(NIM_ADD, &tray) || Shell_NotifyIconW(NIM_MODIFY, &tray);
    if (!added)
        SetTimer(handle, 2, 4000, nullptr);
    else
        KillTimer(handle, 2);
}
void App::save() {
    if (profile.empty()) return;
    std::error_code ec;
    fs::create_directories(profile.parent_path(), ec);
    if (ec) return;
    auto temp = profile;
    temp += L".new";
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    if (!out) return;
    out << show::encode(desk);
    out.close();
    if (out) MoveFileExW(temp.c_str(), profile.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}
void App::layout() {
    for (auto it = pets.begin(); it != pets.end();) {
        if (!desk.find(it->first))
            it = pets.erase(it);
        else
            ++it;
    }
    auto monitor = home();
    auto work = workArea(monitor);
    double scale = density(monitor);
    std::vector<pos::Size> sizes;
    for (auto &p : desk.pets) {
        auto &w = pets[p.id];
        if (!w) {
            w = std::make_unique<PetWindow>(*this);
            w->build(p.id);
        }
        if (!w->scene || !show::sameChoice(w->scene->selection(), p.pick) ||
            (p.pick.id == "band" && standing != desk.options.stand))
            w->load(p.pick);
        if (!p.placed) sizes.push_back(w->goal(scale));
    }
    standing = desk.options.stand;
    auto boxes = pos::rowLayout(sizes, work);
    size_t n = 0;
    std::vector<pos::Box> occupied;
    for (bool manual : {true, false})
        for (auto &p : desk.pets)
            if (p.placed == manual) {
                auto &w = *pets[p.id];
                pos::Box rect;
                if (manual) {
                    auto screen = monitorAt(p.position);
                    rect = pos::place(w.goal(density(screen)), p.position, workArea(screen));
                } else {
                    rect = boxes.at(n++);
                    auto free = pos::freeSpot(rect, work, occupied);
                    if (free.w > 0.) rect = free;
                }
                occupied.push_back(rect);
                w.place(rect);
            }
    if (!desk.find(focused)) focused = desk.pets.empty() ? 0 : desk.pets.front().id;
    wake();
}
void App::drop(PetWindow &w) {
    auto pet = desk.find(w.number);
    if (!pet) return;
    auto screen = MonitorFromWindow(w.handle, MONITOR_DEFAULTTONEAREST);
    auto r = area(w.handle);
    show::Point anchor{(r.left + r.right) * .5, -double(r.bottom)};
    auto box = pos::place(w.goal(density(screen)), anchor, workArea(screen), true);
    pet->placed = true;
    pet->position = pos::base(box);
    w.place(box);
    save();
}
void App::schedule(int ms) {
    if (interval == ms) return;
    if (interval) KillTimer(handle, 1);
    interval = ms;
    if (interval) SetTimer(handle, 1, interval, nullptr);
}
void App::tick() {
    auto clock = now();
    auto mouse = cursor();
    bool lively = false;
    if (!desk.hidden)
        for (auto &item : pets)
            lively |= item.second->tick(clock, mouse);
    if (picker.visible() && IsWindowVisible(picker.sample.handle)) lively |= picker.sample.tick(clock, mouse);
    schedule(desk.options.quiet || (desk.hidden && !picker.visible()) ? 0 : lively ? 16 : 42);
}
void App::menu(int number) {
    auto root = CreatePopupMenu();
    if (!root) return;
    auto add = [&](int action, const wchar_t *s) { AppendMenuW(root, MF_STRING, action, s); };
    auto divider = [&]() { AppendMenuW(root, MF_SEPARATOR, 0, nullptr); };
    if (number) {
        add(Swap, L"更换桌宠…");
        add(Card, L"场景名片…");
        divider();
        if (desk.pets.size() > 1) {
            add(JustThis, L"只留这个");
            add(Remove, L"收起这个");
        } else
            add(Toggle, L"暂时隐藏");
        add(Settings, L"设置…");
    } else {
        if (desk.pets.size() > 1) {
            auto choices = CreatePopupMenu();
            for (size_t i = 0; i < desk.pets.size(); i++)
                AppendMenuW(choices, MF_STRING, MenuPet + i, wide(desk.pets[i].pick.label()).c_str());
            AppendMenuW(root, MF_POPUP, UINT_PTR(choices), L"更换桌宠");
        } else
            add(Swap, L"更换桌宠…");
        add(Add, L"添加桌宠…");
        add(Card, L"场景名片…");
        divider();
        add(Toggle, desk.hidden ? L"重新显示" : L"暂时隐藏");
        add(Settings, L"设置…");
        divider();
        add(Quit, L"退出五月之约");
    }
    auto p = cursor();
    SetForegroundWindow(handle);
    int selected =
        TrackPopupMenuEx(root, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY, p.x, p.y, handle, nullptr);
    DestroyMenu(root);
    PostMessageW(handle, WM_NULL, 0, 0);
    if (selected >= MenuPet && selected - MenuPet < int(desk.pets.size())) {
        number = desk.pets[selected - MenuPet].id;
        selected = Swap;
    }
    if (selected) PostMessageW(handle, choiceEvent, selected, number ? number : focused);
}
void App::handleAction(int action, int number) {
    auto pet = desk.find(number);
    switch (action) {
        case Add:
            picker.open(0);
            return;
        case Swap:
            picker.open(number);
            return;
        case Card:
            gallery.open(pet ? show::page(pet->pick) : 0);
            return;
        case Settings:
            options.open();
            return;
        case Quit:
            save();
            PostQuitMessage(0);
            return;
        case Toggle:
            desk.hidden = !desk.hidden;
            break;
        case JustThis:
            if (picker.visible() && picker.target && picker.target != number) picker.close();
            desk.solo(number);
            break;
        case Remove:
            if (picker.visible() && picker.target == number) picker.close();
            if (desk.pets.size() == 1)
                desk.hidden = true;
            else
                desk.remove(number);
            break;
        case Align:
            desk.align();
            break;
        default:
            return;
    }
    layout();
    save();
}
LRESULT App::message(UINT event, WPARAM a, LPARAM b) {
    if (taskbar && event == taskbar) {
        notify();
        return 0;
    }
    switch (event) {
        case trayEvent:
            if (b == WM_LBUTTONUP || b == WM_RBUTTONUP || b == NIN_KEYSELECT || b == WM_CONTEXTMENU) menu(0);
            return 0;
        case choiceEvent:
            handleAction(int(a), int(b));
            return 0;
        case reopenEvent:
            handleAction(desk.hidden ? Toggle : Swap, focused);
            return 0;
        case WM_TIMER:
            if (a == 1)
                tick();
            else if (a == 2)
                notify();
            return 0;
        case WM_SETTINGCHANGE:
            if (a == SPI_SETWORKAREA) layout();
            return 0;
        case WM_DISPLAYCHANGE:
            layout();
            return 0;
        case WM_QUERYENDSESSION:
            save();
            return TRUE;
        case WM_CLOSE:
            handleAction(Quit, 0);
            return 0;
    }
    return Window::message(event, a, b);
}
} // namespace win
