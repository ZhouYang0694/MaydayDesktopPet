#include "Application.hpp"

namespace win {
Panel::~Panel() {
    destroy();
    if (font) DeleteObject(font);
    if (heading) DeleteObject(heading);
    if (background) DeleteObject(background);
}
void Panel::make(const wchar_t *name, int w, int h) {
    width = w;
    height = h;
    create(WS_EX_TOPMOST | WS_EX_CONTROLPARENT, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN,
           name, w, h);
    size(density(MonitorFromPoint(cursor(), MONITOR_DEFAULTTONEAREST)));
}
void Panel::size(double dpi, const RECT *location) {
    auto mon = location ? MonitorFromRect(location, MONITOR_DEFAULTTONEAREST)
                        : MonitorFromPoint(cursor(), MONITOR_DEFAULTTONEAREST);
    auto work = workArea(mon);
    factor = std::min({dpi, (work.w - 20.) / width, (work.h - 80.) / height});
    factor = std::max(.5, factor);
    RECT b{0, 0, scaled(width, factor), scaled(height, factor)};
    AdjustWindowRectExForDpi(&b, DWORD(GetWindowLongW(handle, GWL_STYLE)), FALSE,
                             DWORD(GetWindowLongW(handle, GWL_EXSTYLE)), UINT(std::lround(dpi * 96.)));
    int w = b.right - b.left, h = b.bottom - b.top;
    auto x = location ? location->left : LONG(pos::midX(work) - w * .5);
    auto y = location ? location->top : LONG(-pos::top(work) + (work.h - h) * .5);
    x = LONG(pos::clamp(x, work.x, pos::right(work) - w));
    y = LONG(pos::clamp(y, -pos::top(work), -work.y - h));
    SetWindowPos(handle, nullptr, x, y, w, h, SWP_NOACTIVATE | SWP_NOZORDER);
    auto newFont = [&](int size, int weight) {
        return CreateFontW(-scaled(size, factor), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FF_DONTCARE,
                           L"Microsoft YaHei UI");
    };
    auto previous = font, oldHead = heading;
    font = newFont(14, FW_NORMAL);
    heading = newFont(23, FW_SEMIBOLD);
    for (auto &c : controls) {
        SendMessageW(c.window, WM_SETFONT, WPARAM(c.large ? heading : font), FALSE);
        move(c.window, c.x, c.y, c.w, c.h);
    }
    if (previous) DeleteObject(previous);
    if (oldHead) DeleteObject(oldHead);
    resize();
    InvalidateRect(handle, nullptr, TRUE);
}
void Panel::move(HWND child, int x, int y, int w, int h) {
    MoveWindow(child, scaled(x, factor), scaled(y, factor), scaled(w, factor), scaled(h, factor), TRUE);
}
HWND Panel::add(const wchar_t *type, const wchar_t *label, DWORD style, int id, int x, int y, int w, int h,
                bool large) {
    auto v = CreateWindowExW(0, type, label, WS_CHILD | WS_VISIBLE | style, 0, 0, 0, 0, handle,
                             reinterpret_cast<HMENU>(INT_PTR(id)), GetModuleHandleW(nullptr), nullptr);
    if (!v) throw std::runtime_error("Control creation failed");
    controls.push_back({v, x, y, w, h, large});
    SendMessageW(v, WM_SETFONT, WPARAM(large ? heading : font), FALSE);
    move(v, x, y, w, h);
    return v;
}
HWND Panel::button(const wchar_t *label, int id, int x, int y, int w, int h, DWORD style) {
    return add(L"BUTTON", label, WS_TABSTOP | style, id, x, y, w, h);
}
void Panel::present() {
    ShowWindow(handle, SW_SHOWNORMAL);
    SetForegroundWindow(handle);
}
void Panel::close() {
    ShowWindow(handle, SW_HIDE);
}
LRESULT Panel::message(UINT event, WPARAM a, LPARAM b) {
    switch (event) {
        case WM_COMMAND:
            command(LOWORD(a), HIWORD(a));
            return 0;
        case WM_HSCROLL:
            if (b) command(GetDlgCtrlID(reinterpret_cast<HWND>(b)), LOWORD(a));
            return 0;
        case WM_DPICHANGED:
            size(LOWORD(a) / 96., reinterpret_cast<RECT *>(b));
            return 0;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            HDC dc = reinterpret_cast<HDC>(a);
            SetBkMode(dc, TRANSPARENT);
            int id = GetDlgCtrlID(reinterpret_cast<HWND>(b));
            SetTextColor(dc, (id == Hint || id == Page) ? RGB(81, 85, 96) : RGB(31, 33, 38));
            return LRESULT(background);
        }
        case WM_DRAWITEM:
            if (a == List) {
                row(*reinterpret_cast<DRAWITEMSTRUCT *>(b));
                return TRUE;
            }
            break;
        case WM_ERASEBKGND: {
            RECT r = sizeOf(handle);
            FillRect(reinterpret_cast<HDC>(a), &r, background);
            return 1;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            auto dc = BeginPaint(handle, &ps);
            FillRect(dc, &ps.rcPaint, background);
            draw(dc);
            EndPaint(handle, &ps);
            return 0;
        }
        case WM_CLOSE:
            close();
            return 0;
    }
    return Window::message(event, a, b);
}

void Picker::open(int id) {
    if (!handle) {
        make(L"更换桌宠", 766, 506);
        auto search = add(L"EDIT", L"", WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, Lookup, 9, 9, 208, 27);
        SendMessageW(search, EM_SETCUEBANNER, TRUE, LPARAM(L"搜索场景、歌曲"));
        SendMessageW(search, EM_SETLIMITTEXT, 96, 0);
        add(L"LISTBOX", L"款式",
            WS_TABSTOP | WS_VSCROLL | LBS_HASSTRINGS | LBS_OWNERDRAWFIXED | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
            List, 0, 44, 226, 462);
        for (auto &style : show::catalog()) {
            auto path = app.media / "thumbs" / (style.id + ".png");
            thumbs.emplace_back(std::make_unique<g::Bitmap>(path.c_str()));
        }
        add(L"STATIC", L"", SS_CENTER, Title, 247, 27, 495, 36, true);
        sample.build(0, handle);
        add(L"STATIC", L"", SS_CENTER, Hint, 242, 322, 505, 27);
        add(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL, Variant, 385, 354, 220, 136);
        for (int i = 0; i < 6; i++)
            button(i ? wide(show::names[i - 1]).c_str() : L"全员", Member + i, 280 + 72 * i, 398, 69, 30,
                   BS_AUTOCHECKBOX | BS_PUSHLIKE);
        button(L"看名片", Details, 250, 458, 93);
        button(L"取消", Cancel, 553, 458, 88);
        button(L"更换", Apply, 652, 458, 90, 30, BS_DEFPUSHBUTTON);
    }
    auto pet = app.desk.find(id);
    target = pet ? id : 0;
    choice = pet ? pet->pick : app.desk.memory("orbs");
    SetWindowTextW(handle, target ? L"更换桌宠" : L"添加桌宠");
    title(handle, Apply, target ? L"更换" : L"添加");
    resetting = true;
    title(handle, Lookup, L"");
    resetting = false;
    auto list = item(handle, List);
    filter();
    size(density(MonitorFromPoint(cursor(), MONITOR_DEFAULTTONEAREST)));
    present();
    SetFocus(list);
    app.wake();
}
void Picker::filter() {
    auto list = item(handle, List);
    auto search = item(handle, Lookup);
    wchar_t input[98] = {};
    int count = GetWindowTextW(search, input, 98);
    char bytes[384] = {};
    if (count > 0) WideCharToMultiByte(CP_UTF8, 0, input, count, bytes, sizeof(bytes) - 1, nullptr, nullptr);
    auto query = show::foldText(bytes);
    SendMessageW(list, WM_SETREDRAW, FALSE, 0);
    SendMessageW(list, LB_RESETCONTENT, 0, 0);
    results = show::search(query);
    int selected = 0;
    for (int i = 0; i < int(results.size()); i++) {
        auto &style = results[i].style();
        if (query.empty() && style.id == choice.id) selected = i;
        SendMessageW(list, LB_ADDSTRING, 0, LPARAM(wide(style.name).c_str()));
    }
    if (results.empty())
        SendMessageW(list, LB_ADDSTRING, 0, LPARAM(L"没有匹配的场景"));
    else {
        if (!query.empty()) choice = results.front().pick(app.desk);
        SendMessageW(list, LB_SETCURSEL, selected, 0);
    }
    EnableWindow(item(handle, Apply), !results.empty());
    EnableWindow(item(handle, Details), !results.empty());
    ShowWindow(sample.handle, results.empty() ? SW_HIDE : SW_SHOWNOACTIVATE);
    if (results.empty()) {
        title(handle, Title, L"没有匹配的场景");
        title(handle, Hint, L"试试「校服」「LOVE」或「三好」");
        ShowWindow(item(handle, Variant), SW_HIDE);
        for (int i = 0; i < 6; i++)
            ShowWindow(item(handle, Member + i), SW_HIDE);
    }
    SendMessageW(list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list, nullptr, TRUE);
    if (!results.empty())
        redraw();
    else
        resize();
}
void Picker::resize() {
    if (!sample.handle) return;
    SendDlgItemMessageW(handle, List, LB_SETITEMHEIGHT, 0, scaled(53, factor));
    auto variants = choice.style().cards.size() > 1;
    bool members = choice.selectable();
    int more = members && variants ? 0 : members || variants ? 24 : 58;
    move(sample.handle, 248, 74, 493, 229 + more);
    move(item(handle, Hint), 241, results.empty() ? 234 : 316 + more, 506, 27);
    move(item(handle, Variant), 385, members ? 351 : 379, 220, 150);
    for (int i = 0; i < choice.optionCount(); i++)
        move(item(handle, Member + i), 496 - 36 * choice.optionCount() + 72 * i, variants ? 396 : 373, 69,
             30);
}
void Picker::redraw() {
    choice.normalize();
    auto &style = choice.style();
    auto combo = item(handle, Variant);
    title(handle, Title, wide(style.name));
    title(handle, Hint, app.desk.options.quiet ? L"已暂停动画，可在设置中恢复。" : wide(choice.card().hint));
    SendMessageW(combo, CB_RESETCONTENT, 0, 0);
    for (auto &v : style.cards)
        SendMessageW(combo, CB_ADDSTRING, 0, LPARAM(wide(v.variant).c_str()));
    SendMessageW(combo, CB_SETCURSEL, choice.index(), 0);
    ShowWindow(combo, style.cards.size() > 1 ? SW_SHOW : SW_HIDE);
    for (int i = 0; i < 6; i++) {
        bool visible = choice.selectable() && i < choice.optionCount();
        if (visible) {
            title(handle, Member + i, wide(choice.optionLabel(i)));
            check(handle, Member + i, show::selected(choice, choice.option(i)));
        }
        ShowWindow(item(handle, Member + i), visible ? SW_SHOW : SW_HIDE);
    }
    resize();
    sample.load(choice);
    app.wake();
}
void Picker::row(DRAWITEMSTRUCT &info) {
    if (info.itemID == UINT(-1)) return;
    if (results.empty()) {
        auto r = info.rcItem;
        FillRect(info.hDC, &r, GetSysColorBrush(COLOR_WINDOW));
        SetTextColor(info.hDC, GetSysColor(COLOR_GRAYTEXT));
        SetBkMode(info.hDC, TRANSPARENT);
        DrawTextW(info.hDC, L"没找到，换个词试试", -1, &r,
                  DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
        return;
    }
    if (info.itemID >= results.size()) return;
    const auto &result = results[info.itemID];
    if (result.index >= thumbs.size()) return;
    bool focus = (info.itemState & ODS_SELECTED) != 0;
    auto &style = result.style();
    auto r = info.rcItem;
    COLORREF bg = focus ? GetSysColor(COLOR_HIGHLIGHT) : GetSysColor(COLOR_WINDOW);
    auto brush = CreateSolidBrush(bg);
    FillRect(info.hDC, &r, brush);
    DeleteObject(brush);
    auto &icon = thumbs[result.index];
    if (icon && icon->GetLastStatus() == g::Ok) {
        g::Graphics context(info.hDC);
        context.SetInterpolationMode(g::InterpolationModeHighQualityBilinear);
        context.DrawImage(icon.get(), r.left + scaled(6, factor), r.top + scaled(7, factor),
                          scaled(51, factor), scaled(38, factor));
    }
    auto before = SelectObject(info.hDC, font);
    SetBkMode(info.hDC, TRANSPARENT);
    auto text = [&](const std::string &s, int offset, COLORREF color) {
        auto box = r;
        box.left += scaled(64, factor);
        box.top += scaled(offset, factor);
        box.right -= 5;
        SetTextColor(info.hDC, focus ? GetSysColor(COLOR_HIGHLIGHTTEXT) : color);
        DrawTextW(info.hDC, wide(s).c_str(), -1, &box, DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    };
    text(style.name, 5, GetSysColor(COLOR_WINDOWTEXT));
    text(result.variant >= 0 && style.cards.size() > 1 ? style.cards[result.variant].variant : style.section,
         27, GetSysColor(COLOR_GRAYTEXT));
    SelectObject(info.hDC, before);
    if (info.itemState & ODS_FOCUS) DrawFocusRect(info.hDC, &r);
}
void Picker::command(int id, int code) {
    if (id == Lookup && code == EN_CHANGE) {
        if (!resetting && sample.handle) filter();
        return;
    }
    if (id == List && code == LBN_SELCHANGE) {
        int index = int(SendDlgItemMessageW(handle, List, LB_GETCURSEL, 0, 0));
        if (index >= 0 && index < int(results.size())) {
            choice = results[index].pick(app.desk);
            redraw();
        }
    } else if (id == Variant && code == CBN_SELCHANGE) {
        int next = int(SendDlgItemMessageW(handle, Variant, CB_GETCURSEL, 0, 0));
        if (next >= 0) {
            choice.variant = next;
            redraw();
        }
    } else if (id >= Member && id < Member + 6 && code == BN_CLICKED) {
        if (id - Member >= choice.optionCount()) return;
        show::select(choice, choice.option(id - Member));
        redraw();
    } else if (id == Details)
        app.gallery.open(show::page(choice));
    else if (id == Cancel || id == IDCANCEL)
        close();
    else if (id == Apply || id == IDOK || (id == List && code == LBN_DBLCLK)) {
        if (results.empty()) return;
        app.focused = app.desk.put(choice, target);
        app.layout();
        app.save();
        close();
    }
}
void Picker::close() {
    Panel::close();
    sample.scene.reset();
    app.wake();
}

void Gallery::open(int number) {
    if (!handle) {
        make(L"场景名片", 720, 416);
        button(L"查看出处", Source, 16, 373, 102);
        add(L"STATIC", L"", SS_CENTER, Page, 280, 379, 160, 21);
        button(L"上一张", Previous, 512, 373, 90);
        button(L"下一张", Next, 613, 373, 90);
    }
    index = show::turn(number, 0);
    auto &card = show::album()[index].card();
    page = std::make_unique<g::Bitmap>((app.media / "cards" / (card.key + ".jpg")).c_str());
    title(handle, Page, std::to_wstring(index + 1) + L" / " + std::to_wstring(show::album().size()));
    auto name = L"场景名片 · " + wide(card.title);
    SetWindowTextW(handle, name.c_str());
    if (!visible()) size(density(MonitorFromPoint(cursor(), MONITOR_DEFAULTTONEAREST)));
    InvalidateRect(handle, nullptr, FALSE);
    present();
}
void Gallery::draw(HDC dc) {
    if (!page) return;
    g::Graphics g2(dc);
    g2.SetInterpolationMode(g::InterpolationModeHighQualityBicubic);
    g2.DrawImage(page.get(), 0, 0, scaled(720, factor), scaled(360, factor));
}
void Gallery::command(int id, int code) {
    if (id == Previous) open(index - 1);
    if (id == Next) open(index + 1);
    if (id == IDCANCEL) close();
    if (id == Source) {
        auto link = show::album()[index].card().source;
        if (link.rfind("https://", 0) == 0)
            ShellExecuteW(handle, L"open", wide(link).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}
void Gallery::close() {
    Panel::close();
    page.reset();
}

void Options::open() {
    if (!handle) {
        make(L"五月之约设置", 434, 338);
        add(L"STATIC", L"桌宠大小", SS_LEFT, Title, 26, 29, 81, 23);
        auto slider =
            add(TRACKBAR_CLASSW, L"大小", WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, Scale, 110, 23, 224, 35);
        SendMessageW(slider, TBM_SETRANGE, TRUE, MAKELPARAM(10, 40));
        add(L"STATIC", L"", SS_RIGHT, ScaleValue, 333, 29, 72, 28);
        button(L"始终显示在其他窗口上方", Above, 26, 69, 380, 28, BS_AUTOCHECKBOX);
        button(L"暂停动画", Pause, 26, 107, 380, 28, BS_AUTOCHECKBOX);
        button(L"显示「坐在舞台边」的底座", Stand, 26, 145, 380, 28, BS_AUTOCHECKBOX);
        button(L"让鼠标穿过桌宠", Pass, 26, 183, 380, 28, BS_AUTOCHECKBOX);
        add(L"STATIC", L"可从任务栏的粉球图标恢复拖动和点击。", SS_LEFT, Hint, 48, 216, 365, 40);
        button(L"沿桌面底部排好", Align, 24, 283, 145);
        button(L"完成", Done, 322, 283, 88, 30, BS_DEFPUSHBUTTON);
    }
    auto &o = app.desk.options;
    size(density(MonitorFromPoint(cursor(), MONITOR_DEFAULTTONEAREST)));
    check(handle, Above, o.top);
    check(handle, Pause, o.quiet);
    check(handle, Pass, o.pass);
    check(handle, Stand, o.stand);
    SendDlgItemMessageW(handle, Scale, TBM_SETPOS, TRUE, o.scale / 5);
    title(handle, ScaleValue, std::to_wstring(o.scale) + L"%");
    present();
}
void Options::command(int id, int code) {
    if (id == Done || id == IDOK || id == IDCANCEL) {
        close();
        return;
    }
    if (id == Align) {
        app.handleAction(Align, 0);
        return;
    }
    if (id != Scale && id != Above && id != Pause && id != Pass && id != Stand) return;
    auto &o = app.desk.options;
    o.scale = int(SendDlgItemMessageW(handle, Scale, TBM_GETPOS, 0, 0)) * 5;
    o.validate();
    title(handle, ScaleValue, std::to_wstring(o.scale) + L"%");
    o.top = checked(handle, Above);
    o.pass = checked(handle, Pass);
    o.stand = checked(handle, Stand);
    o.quiet = checked(handle, Pause);
    app.layout();
    app.save();
    if ((id == Stand || id == Pause) && app.picker.visible()) app.picker.redraw();
}
} // namespace win
