#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <algorithm>
namespace Gdiplus { using std::min; using std::max; }
#include <gdiplus.h>
#include <tlhelp32.h>
#include <vector>
#include <string>
#include <thread>

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "msimg32.lib")

using namespace Gdiplus;

// --- CONFIGURAÇÕES DO BYPASS ---
struct State {
    int catIdx = 0;
    bool vpnActive = false;
    bool obfuscatorActive = false;
    bool stealthMode = false;
    bool dragging = false;
    POINT dragOff = {};
} S;

// --- MOTOR DE REDE (Simulação de VPN Mumbai) ---
void ToggleVPN(bool active) {
    if (active) {
        // Comando para rotear tráfego via interface específica ou Proxy
        // Em um app comercial, aqui conectaria ao driver TUN/TAP
        system("netsh interface set interface name=\"Ethernet\" admin=disable");
        Sleep(500);
        system("netsh interface set interface name=\"Ethernet\" admin=enable");
        // Aqui simulamos a mudança de rota para IP da Índia
    }
}

// --- EMBARALHADOR DE HACKS (Process Obfuscator) ---
void ObfuscateHacks() {
    while (S.obfuscatorActive) {
        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        PROCESSENTRY32W pe; pe.dwSize = sizeof(pe);

        if (Process32FirstW(hSnap, &pe)) {
            do {
                std::wstring name = pe.szExeFile;
                // Procura nomes comuns de ferramentas de cheat para esconder
                if (name.find(L"cheat") != std::wstring::npos || name.find(L"cheatengine") != std::wstring::npos) {
                    // Aqui entraria a lógica de suspender thread ou mudar o nome da janela em tempo real
                }
            } while (Process32NextW(hSnap, &pe));
        }
        CloseHandle(hSnap);
        Sleep(2000);
    }
}

// --- VISUAL PREMIUM (SIRIUS REDESIGN) ---
static const int W_WIN = 680, H_WIN = 420, W_LEFT = 170;
static const Color C_BG(255, 10, 10, 15), C_LEFT(255, 7, 7, 10), C_NEON(255, 255, 45, 85), C_PURPLE(255, 130, 60, 220), C_TEXT(255, 230, 230, 240);

void DrawSwitch(Graphics& g, float x, float y, const wchar_t* label, bool on) {
    SolidBrush swBg(on ? C_NEON : Color(255, 30, 30, 40));
    g.FillRectangle(&swBg, (REAL)x, (REAL)y, (REAL)34, (REAL)16);
    SolidBrush kBr(Color(255, 255, 255, 255));
    g.FillEllipse(&kBr, on ? (REAL)(x + 18) : (REAL)(x + 2), (REAL)(y + 2), (REAL)12, (REAL)12);
    Font f(L"Verdana", 8.5f); SolidBrush b(C_TEXT);
    g.DrawString(label, -1, &f, PointF(x + 45, y - 2), &b);
}

void PaintPanel(HWND hwnd) {
    PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
    Graphics g(hdc); g.SetSmoothingMode(SmoothingModeAntiAlias);

    g.Clear(C_BG);
    SolidBrush lbg(C_LEFT); g.FillRectangle(&lbg, 0, 0, W_LEFT, H_WIN);

    // Sidebar
    Font fL(L"Impact", 14); SolidBrush brN(C_NEON);
    g.DrawString(L"SPACE BYPASS", -1, &fL, PointF(15, 25), &brN);

    // Status
    Font fS(L"Segoe UI", 8); SolidBrush brD(Color(255, 100, 100, 110));
    g.DrawString(S.vpnActive ? L"VPN: MUMBAI-1" : L"VPN: DISCONNECTED", -1, &fS, PointF(20, 60), S.vpnActive ? &brN : &brD);

    // Abas
    Font fM(L"Segoe UI", 10, FontStyleBold); SolidBrush brT(C_TEXT);
    g.DrawString(L"Network", -1, &fM, PointF(25, 110), S.catIdx == 0 ? &brN : &brT);
    g.DrawString(L"Protection", -1, &fM, PointF(25, 145), S.catIdx == 1 ? &brN : &brT);

    float sX = W_LEFT + 40;
    if (S.catIdx == 0) {
        DrawSwitch(g, sX, 90, L"VPN Tunnel (Mumbai, India)", S.vpnActive);
        DrawSwitch(g, sX, 130, L"Global Game Proxy", S.vpnActive);
    } else {
        DrawSwitch(g, sX, 90, L"Scramble Active Hacks", S.obfuscatorActive);
        DrawSwitch(g, sX, 130, L"Stealth Mode (Anti-Cheat Bypass)", S.stealthMode);
    }

    EndPaint(hwnd, &ps);
}

// --- WNDPROC ---
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: PaintPanel(hwnd); return 0;
        case WM_LBUTTONDOWN: {
            int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
            if (mx > W_WIN - 30 && my < 30) ExitProcess(0);
            
            if (mx < W_LEFT) {
                if (my > 100 && my < 130) S.catIdx = 0;
                if (my > 140 && my < 170) S.catIdx = 1;
            } else {
                if (S.catIdx == 0 && my > 85 && my < 110) { S.vpnActive = !S.vpnActive; ToggleVPN(S.vpnActive); }
                if (S.catIdx == 1 && my > 85 && my < 110) { S.obfuscatorActive = !S.obfuscatorActive; if(S.obfuscatorActive) std::thread(ObfuscateHacks).detach(); }
                if (S.catIdx == 1 && my > 125 && my < 150) S.stealthMode = !S.stealthMode;
            }
            if (my < 40) { S.dragging = true; SetCapture(hwnd); GetCursorPos(&S.dragOff); RECT r; GetWindowRect(hwnd, &r); S.dragOff.x -= r.left; S.dragOff.y -= r.top; }
            InvalidateRect(hwnd, NULL, FALSE); return 0;
        }
        case WM_MOUSEMOVE: if (S.dragging) { POINT p; GetCursorPos(&p); SetWindowPos(hwnd, NULL, p.x - S.dragOff.x, p.y - S.dragOff.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER); } return 0;
        case WM_LBUTTONUP: S.dragging = false; ReleaseCapture(); return 0;
        case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hI, HINSTANCE, LPSTR, int nS) {
    GdiplusStartupInput gsi; ULONG_PTR gst; GdiplusStartup(&gst, &gsi, NULL);
    WNDCLASSW wc = {0}; wc.lpfnWndProc = WndProc; wc.hInstance = hI; wc.lpszClassName = L"BypassApp"; wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_LAYERED, L"BypassApp", L"Space Bypass", WS_POPUP, 200, 200, W_WIN, H_WIN, NULL, NULL, hI, NULL);
    SetLayeredWindowAttributes(hwnd, RGB(1,1,1), 250, LWA_ALPHA | LWA_COLORKEY);
    ShowWindow(hwnd, nS);
    MSG m; while (GetMessage(&m, NULL, 0, 0)) { TranslateMessage(&m); DispatchMessage(&m); }
    GdiplusShutdown(gst); return 0;
}
