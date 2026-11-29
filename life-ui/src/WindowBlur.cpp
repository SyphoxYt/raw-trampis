#include "WindowBlur.hpp"

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>

namespace {
    struct ACCENT_POLICY {
        int AccentState;
        int AccentFlags;
        int GradientColor;
        int AnimationId;
    };

    struct WINDOWCOMPOSITIONATTRIBDATA {
        int Attrib;
        PVOID pvData;
        SIZE_T cbData;
    };

    using pSetWindowCompositionAttribute = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
}
#endif

namespace lifeui {
    void applyLiquidGlassWindowEffects(QWindow* window) {
        #ifdef Q_OS_WIN
        if (!window) return;
        HWND hwnd = reinterpret_cast<HWND>(window->winId());
        if (!hwnd) return;

        // Allow taskbar minimize/restore and smooth system snap behavior on frameless panel window
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        style |= WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU;
        SetWindowLongPtrW(hwnd, GWL_STYLE, style);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOACTIVATE);

        // Rounded corners on Windows 11
        DWM_WINDOW_CORNER_PREFERENCE cornerPref = DWMWCP_ROUND;
        DwmSetWindowAttribute(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &cornerPref, sizeof(cornerPref));

        // Extend glass frame into entire client area
        MARGINS margins{-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);

        // Prefer Windows 11 hardware-composited Transient/Acrylic backdrop (smooth during drag/resize)
        int backdropType = 3; // DWMSBT_TRANSIENTWINDOW (Acrylic)
        HRESULT hr = DwmSetWindowAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &backdropType, sizeof(backdropType));
        if (FAILED(hr)) {
            // Fallback for Windows 10 (avoid ACCENT_ENABLE_ACRYLICBLURBEHIND which lags on drag/resize)
            if (auto* user32 = GetModuleHandleW(L"user32.dll")) {
                auto setWca = reinterpret_cast<pSetWindowCompositionAttribute>(
                    GetProcAddress(user32, "SetWindowCompositionAttribute")
                );
                if (setWca) {
                    ACCENT_POLICY policy{};
                    policy.AccentState = 3; // ACCENT_ENABLE_BLURBEHIND
                    policy.AccentFlags = 2;
                    policy.GradientColor = 0x240B101C;
                    WINDOWCOMPOSITIONATTRIBDATA data{19 /* WCA_ACCENT_POLICY */, &policy, sizeof(policy)};
                    setWca(hwnd, &data);
                }
            }
        }
        #else
        (void)window;
        #endif
    }

    void focusGeometryDashWindow() {
        #ifdef Q_OS_WIN
        if (HWND gdHwnd = FindWindowW(nullptr, L"Geometry Dash")) {
            SetForegroundWindow(gdHwnd);
        }
        #endif
    }
}
