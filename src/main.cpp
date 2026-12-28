#include <windows.h>
#include <string>

namespace {
constexpr wchar_t kClassName[] = L"SoyoYsOverlayWindow";
constexpr int kDefaultRadius = 120;
int g_radius = kDefaultRadius;
bool g_visible = true;
HWND g_window = nullptr;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_HOTKEY:
        if (wParam == 1) {
            g_visible = !g_visible;
            ShowWindow(hwnd, g_visible ? SW_SHOW : SW_HIDE);
        } else if (wParam == 2) {
            PostQuitMessage(0);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT client{};
        GetClientRect(hwnd, &client);
        const int cx = (client.right - client.left) / 2;
        const int cy = (client.bottom - client.top) / 2;
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(90, 210, 255));
        HGDIOBJ oldPen = SelectObject(dc, pen);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
        Ellipse(dc, cx - g_radius, cy - g_radius, cx + g_radius, cy + g_radius);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(pen);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        UnregisterHotKey(hwnd, 1);
        UnregisterHotKey(hwnd, 2);
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    if (!RegisterClassExW(&wc)) return 1;

    const int width = GetSystemMetrics(SM_CXSCREEN);
    const int height = GetSystemMetrics(SM_CYSCREEN);
    g_window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
        kClassName, L"soyo.ys - visual FOV guide", WS_POPUP,
        0, 0, width, height, nullptr, nullptr, instance, nullptr);
    if (!g_window) return 2;

    SetLayeredWindowAttributes(g_window, RGB(0, 0, 0), 0, LWA_COLORKEY);
    RegisterHotKey(g_window, 1, MOD_NOREPEAT, VK_F8);
    RegisterHotKey(g_window, 2, MOD_NOREPEAT, VK_END);
    ShowWindow(g_window, SW_SHOW);
    UpdateWindow(g_window);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
