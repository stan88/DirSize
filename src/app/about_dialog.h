#pragma once
// "About DirSize" (the "..." menu): name, version, what it is, copyright and
// license, and a button to the project page. A modal dialog from the
// DIALOGEX template IDD_ABOUT in dirsize.rc; the text comes from the string
// tables, so it follows the chosen language. No network access: the button
// only opens the fixed project page in the browser.

#include <windows.h>

#include "ui/palette.h"

namespace dirsize::app {

// The page the dialog's button opens (fixed).
inline constexpr wchar_t kProjectPage[] = L"https://github.com/stan88/DirSize";

// Shows the dialog and returns when it is closed. `palette` gives the colors
// of the current theme (light, dark or high contrast).
void ShowAboutDialog(HINSTANCE instance, HWND owner, const ui::Palette& palette, const wchar_t* version,
                     const wchar_t* copyright);

}  // namespace dirsize::app
