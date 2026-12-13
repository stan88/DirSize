#include "app/about_dialog.h"

#include <shellapi.h>

#include "app/about_ids.h"
#include "ui/string_ids.h"
#include "ui/strings.h"
#include "ui/theme.h"

namespace dirsize::app {

namespace {

constexpr WORD kAppIcon = 1;              // the ICON resource in dirsize.rc
constexpr UINT kRefreshDpi = WM_APP + 1;  // rebuild the name font and the icon
constexpr int kIconDip = 48;

struct AboutState {
    ui::Palette palette;
    const wchar_t* version = L"";
    const wchar_t* copyright = L"";
    HBRUSH background = nullptr;
    HFONT nameFont = nullptr;
    HICON icon = nullptr;
};

// A larger, semibold copy of the dialog font for the program name.
HFONT MakeNameFont(HWND dialog) {
    HFONT base = reinterpret_cast<HFONT>(SendMessageW(dialog, WM_GETFONT, 0, 0));
    LOGFONTW lf{};
    if (!base || !GetObjectW(base, sizeof(lf), &lf)) return nullptr;
    lf.lfHeight = lf.lfHeight * 3 / 2;
    lf.lfWeight = FW_SEMIBOLD;
    return CreateFontIndirectW(&lf);
}

// The name font and the icon depend on the DPI of the dialog's monitor.
void ApplyDpiResources(HWND dialog, AboutState* s) {
    if (s->nameFont) DeleteObject(s->nameFont);
    s->nameFont = MakeNameFont(dialog);
    if (s->nameFont) SendDlgItemMessageW(dialog, IDC_ABOUT_NAME, WM_SETFONT, reinterpret_cast<WPARAM>(s->nameFont), TRUE);

    const int size = MulDiv(kIconDip, static_cast<int>(GetDpiForWindow(dialog)), 96);
    HICON icon = static_cast<HICON>(LoadImageW(reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(dialog, GWLP_HINSTANCE)),
                                               MAKEINTRESOURCEW(kAppIcon), IMAGE_ICON, size, size, LR_DEFAULTCOLOR));
    if (icon) {
        SendDlgItemMessageW(dialog, IDC_ABOUT_ICON, STM_SETICON, reinterpret_cast<WPARAM>(icon), 0);
        if (s->icon) DestroyIcon(s->icon);
        s->icon = icon;
    }
}

void OnInit(HWND dialog, AboutState* s) {
    SetWindowLongPtrW(dialog, DWLP_USER, reinterpret_cast<LONG_PTR>(s));
    s->background = CreateSolidBrush(s->palette.background);
    ui::ThemeWatcher::ApplyTitleBar(dialog, s->palette.dark && !s->palette.highContrast);

    SetWindowTextW(dialog, ui::Text(IDS_MENU_ABOUT).c_str());
    SetDlgItemTextW(dialog, IDC_ABOUT_NAME, ui::Text(IDS_APP_TITLE).c_str());
    SetDlgItemTextW(dialog, IDC_ABOUT_VERSION, ui::Format(IDS_ABOUT_VERSION, {s->version}).c_str());
    SetDlgItemTextW(dialog, IDC_ABOUT_DESC, ui::Text(IDS_ABOUT_DESCRIPTION).c_str());
    SetDlgItemTextW(dialog, IDC_ABOUT_COPYRIGHT, s->copyright);
    SetDlgItemTextW(dialog, IDC_ABOUT_WEBSITE, ui::Text(IDS_ABOUT_WEBSITE).c_str());
    SetDlgItemTextW(dialog, IDOK, ui::Text(IDS_ABOUT_CLOSE).c_str());
    ApplyDpiResources(dialog, s);
}

void OnDestroy(AboutState* s) {
    if (s->background) DeleteObject(s->background);
    if (s->nameFont) DeleteObject(s->nameFont);
    if (s->icon) DestroyIcon(s->icon);
    s->background = nullptr;
    s->nameFont = nullptr;
    s->icon = nullptr;
}

INT_PTR CALLBACK AboutProc(HWND dialog, UINT msg, WPARAM wp, LPARAM lp) {
    auto* s = reinterpret_cast<AboutState*>(GetWindowLongPtrW(dialog, DWLP_USER));
    switch (msg) {
        case WM_INITDIALOG:
            OnInit(dialog, reinterpret_cast<AboutState*>(lp));
            return TRUE;  // the focus goes to the first tab stop, the default button
        case WM_CTLCOLORDLG:
            if (!s) break;
            return reinterpret_cast<INT_PTR>(s->background);
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            if (!s) break;
            HDC dc = reinterpret_cast<HDC>(wp);
            const int id = GetDlgCtrlID(reinterpret_cast<HWND>(lp));
            const bool secondary = id == IDC_ABOUT_VERSION || id == IDC_ABOUT_COPYRIGHT;
            SetTextColor(dc, secondary ? s->palette.secondaryText : s->palette.text);
            SetBkColor(dc, s->palette.background);
            return reinterpret_cast<INT_PTR>(s->background);
        }
        case WM_DPICHANGED:
            // The dialog manager rescales the template's font and controls
            // (per-monitor v2); the name font and the icon are ours.
            PostMessageW(dialog, kRefreshDpi, 0, 0);
            return FALSE;
        case kRefreshDpi:
            if (s) ApplyDpiResources(dialog, s);
            return TRUE;
        case WM_COMMAND:
            switch (LOWORD(wp)) {
                case IDC_ABOUT_WEBSITE:
                    ShellExecuteW(dialog, nullptr, kProjectPage, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;
                case IDOK:
                case IDCANCEL:  // Esc and the close button
                    EndDialog(dialog, LOWORD(wp));
                    return TRUE;
            }
            break;
        case WM_DESTROY:
            if (s) OnDestroy(s);
            break;
    }
    return FALSE;
}

}  // namespace

void ShowAboutDialog(HINSTANCE instance, HWND owner, const ui::Palette& palette, const wchar_t* version,
                     const wchar_t* copyright) {
    AboutState state;
    state.palette = palette;
    state.version = version;
    state.copyright = copyright;
    DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_ABOUT), owner, AboutProc, reinterpret_cast<LPARAM>(&state));
}

}  // namespace dirsize::app
