#include <windows.h>
#include <commctrl.h>
#include <string>

#pragma comment(lib, "comctl32.lib")

namespace {
constexpr wchar_t kPanelClass[] = L"SoyoYsPanel";
constexpr wchar_t kOverlayClass[] = L"SoyoYsOverlay";
HWND g_panel{}, g_overlay{}, g_radiusSlider{}, g_radiusLabel{}, g_circleCheck{}, g_crossCheck{}, g_status{};
int g_radius = 120;
COLORREF g_color = RGB(90, 210, 255);
bool g_overlayOn = true, g_circleOn = true, g_crossOn = true;

void SaveSettings() {
    wchar_t value[32]{};
    wsprintfW(value, L"%d", g_radius);
    WritePrivateProfileStringW(L"visuals", L"radius", value, L"soyo.ys.ini");
    WritePrivateProfileStringW(L"visuals", L"circle", g_circleOn ? L"1" : L"0", L"soyo.ys.ini");
    WritePrivateProfileStringW(L"visuals", L"crosshair", g_crossOn ? L"1" : L"0", L"soyo.ys.ini");
}
void LoadSettings() {
    g_radius = GetPrivateProfileIntW(L"visuals", L"radius", 120, L"soyo.ys.ini");
    g_radius = (g_radius < 20 ? 20 : (g_radius > 500 ? 500 : g_radius));
    g_circleOn = GetPrivateProfileIntW(L"visuals", L"circle", 1, L"soyo.ys.ini") != 0;
    g_crossOn = GetPrivateProfileIntW(L"visuals", L"crosshair", 1, L"soyo.ys.ini") != 0;
}
void RefreshOverlay() { if (g_overlay) InvalidateRect(g_overlay, nullptr, TRUE); }
void UpdateLabels() {
    wchar_t s[64]{};
    wsprintfW(s, L"FOV radius: %d px", g_radius);
    SetWindowTextW(g_radiusLabel, s);
    SetWindowTextW(g_status, g_overlayOn ? L"OVERLAY: ON   |   F8 toggle   |   END exit" : L"OVERLAY: OFF   |   F8 toggle   |   END exit");
}
LRESULT CALLBACK OverlayProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{}; HDC dc = BeginPaint(hwnd, &ps);
        RECT r{}; GetClientRect(hwnd, &r);
        int x = (r.right-r.left)/2, y = (r.bottom-r.top)/2;
        HPEN pen = CreatePen(PS_SOLID, 2, g_color);
        HGDIOBJ oldP = SelectObject(dc, pen);
        HGDIOBJ oldB = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
        if (g_circleOn) Ellipse(dc, x-g_radius, y-g_radius, x+g_radius, y+g_radius);
        if (g_crossOn) {
            MoveToEx(dc, x-10, y, nullptr); LineTo(dc, x-3, y);
            MoveToEx(dc, x+3, y, nullptr); LineTo(dc, x+10, y);
            MoveToEx(dc, x, y-10, nullptr); LineTo(dc, x, y-3);
            MoveToEx(dc, x, y+3, nullptr); LineTo(dc, x, y+10);
        }
        SelectObject(dc, oldB); SelectObject(dc, oldP); DeleteObject(pen);
        EndPaint(hwnd, &ps); return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void AddLabel(HWND p, const wchar_t* t, int x, int y, int w, int h) {
    CreateWindowW(L"STATIC", t, WS_CHILD|WS_VISIBLE, x,y,w,h,p,nullptr,nullptr,nullptr);
}
LRESULT CALLBACK PanelProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        CreateWindowW(L"STATIC", L"soyo.ys", WS_CHILD|WS_VISIBLE, 24,18,300,36,hwnd,nullptr,nullptr,nullptr);
        CreateWindowW(L"STATIC", L"VISUAL OVERLAY  /  TRAINING TOOLS", WS_CHILD|WS_VISIBLE, 25,53,350,22,hwnd,nullptr,nullptr,nullptr);
        AddLabel(hwnd,L"VISUALS",25,95,250,24);
        g_circleCheck = CreateWindowW(L"BUTTON",L"FOV circle",WS_CHILD|WS_VISIBLE|BS_AUTOCHECKBOX,25,130,150,26,hwnd,(HMENU)101,nullptr,nullptr);
        g_crossCheck = CreateWindowW(L"BUTTON",L"Center crosshair",WS_CHILD|WS_VISIBLE|BS_AUTOCHECKBOX,25,162,180,26,hwnd,(HMENU)102,nullptr,nullptr);
        SendMessageW(g_circleCheck,BM_SETCHECK,g_circleOn,0);
        SendMessageW(g_crossCheck,BM_SETCHECK,g_crossOn,0);
        g_radiusLabel = CreateWindowW(L"STATIC",L"",WS_CHILD|WS_VISIBLE,25,205,220,24,hwnd,nullptr,nullptr,nullptr);
        g_radiusSlider = CreateWindowW(TRACKBAR_CLASSW,L"",WS_CHILD|WS_VISIBLE|TBS_AUTOTICKS,25,232,330,42,hwnd,(HMENU)103,nullptr,nullptr);
        SendMessageW(g_radiusSlider,TBM_SETRANGE,TRUE,MAKELONG(20,500));
        SendMessageW(g_radiusSlider,TBM_SETPOS,TRUE,g_radius);
        AddLabel(hwnd,L"COLOR",25,295,150,22);
        HWND colors = CreateWindowW(L"COMBOBOX",L"",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,25,320,220,150,hwnd,(HMENU)104,nullptr,nullptr);
        SendMessageW(colors,CB_ADDSTRING,0,(LPARAM)L"Cyan"); SendMessageW(colors,CB_ADDSTRING,0,(LPARAM)L"Green");
        SendMessageW(colors,CB_ADDSTRING,0,(LPARAM)L"White"); SendMessageW(colors,CB_SETCURSEL,0,0);
        CreateWindowW(L"BUTTON",L"Save config",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,25,375,130,34,hwnd,(HMENU)105,nullptr,nullptr);
        CreateWindowW(L"BUTTON",L"Toggle overlay (F8)",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,165,375,165,34,hwnd,(HMENU)106,nullptr,nullptr);
        g_status = CreateWindowW(L"STATIC",L"",WS_CHILD|WS_VISIBLE,25,430,370,26,hwnd,nullptr,nullptr,nullptr);
        AddLabel(hwnd,L"Visual-only tools. No game memory access, opponent ESP, aim automation or anti-cheat bypass.",25,470,410,42);
        UpdateLabels(); return 0;
    }
    case WM_HSCROLL:
        if ((HWND)lp == g_radiusSlider) { g_radius=(int)SendMessageW(g_radiusSlider,TBM_GETPOS,0,0); UpdateLabels(); RefreshOverlay(); }
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 101: g_circleOn=SendMessageW(g_circleCheck,BM_GETCHECK,0,0)==BST_CHECKED; RefreshOverlay(); break;
        case 102: g_crossOn=SendMessageW(g_crossCheck,BM_GETCHECK,0,0)==BST_CHECKED; RefreshOverlay(); break;
        case 104: {
            HWND c=(HWND)lp; int n=(int)SendMessageW(c,CB_GETCURSEL,0,0);
            g_color = n==1 ? RGB(80,230,130) : (n==2 ? RGB(245,245,245) : RGB(90,210,255)); RefreshOverlay(); break;
        }
        case 105: SaveSettings(); SetWindowTextW(g_status,L"Config saved to soyo.ys.ini"); break;
        case 106: g_overlayOn=!g_overlayOn; ShowWindow(g_overlay,g_overlayOn?SW_SHOW:SW_HIDE); UpdateLabels(); break;
        } return 0;
    case WM_HOTKEY:
        if (wp==1) { g_overlayOn=!g_overlayOn; ShowWindow(g_overlay,g_overlayOn?SW_SHOW:SW_HIDE); UpdateLabels(); }
        if (wp==2) DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY: UnregisterHotKey(hwnd,1); UnregisterHotKey(hwnd,2); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int) {
    INITCOMMONCONTROLSEX icc{sizeof(icc),ICC_BAR_CLASSES}; InitCommonControlsEx(&icc); LoadSettings();
    WNDCLASSEXW ov{sizeof(ov)}; ov.lpfnWndProc=OverlayProc; ov.hInstance=instance; ov.lpszClassName=kOverlayClass; ov.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH); RegisterClassExW(&ov);
    WNDCLASSEXW pc{sizeof(pc)}; pc.lpfnWndProc=PanelProc; pc.hInstance=instance; pc.lpszClassName=kPanelClass; pc.hCursor=LoadCursor(nullptr,IDC_ARROW); pc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassExW(&pc);
    int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN);
    g_overlay=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,kOverlayClass,L"soyo.ys overlay",WS_POPUP,0,0,sw,sh,nullptr,nullptr,instance,nullptr);
    SetLayeredWindowAttributes(g_overlay,RGB(0,0,0),0,LWA_COLORKEY);
    g_panel=CreateWindowExW(WS_EX_TOPMOST,kPanelClass,L"soyo.ys | Control panel",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,180,140,470,570,nullptr,nullptr,instance,nullptr);
    if(!g_overlay||!g_panel) return 1;
    RegisterHotKey(g_panel,1,MOD_NOREPEAT,VK_F8); RegisterHotKey(g_panel,2,MOD_NOREPEAT,VK_END);
    ShowWindow(g_overlay,SW_SHOW); ShowWindow(g_panel,SW_SHOW); UpdateWindow(g_panel);
    MSG m{}; while(GetMessageW(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);} return (int)m.wParam;
}
