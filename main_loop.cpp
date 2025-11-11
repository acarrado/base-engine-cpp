#include "main_loop.h"
#include <windows.h>
#include <dwmapi.h>
#include <wingdi.h>

#pragma comment(lib, "dwmapi.lib")

bool MainLoop::create(wchar_t* title, int w, int h) {
    width = w;
    height = h;

    WNDCLASS wc = {};
    wc.lpfnWndProc = staticWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "MainLoop";
    RegisterClass(&wc);
    wchar_t className[] = L"MainLoop";

    hwnd = CreateWindowExW(0, className, title,
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        nullptr, nullptr, hInstance, this);

    if (!hwnd) return false;

    ShowWindow(hwnd, SW_SHOW);
    hdc = GetDC(hwnd);
    backDC = CreateCompatibleDC(hdc);
    backBitmap = CreateCompatibleBitmap(hdc, width, height);
    SelectObject(backDC, backBitmap);
    return true;
}

void MainLoop::run() {
    MSG msg = {};
    while (msg.message != WM_QUIT) {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        draw();
        DwmFlush(); // sync with screen refresh
        BitBlt(hdc, 0, 0, width, height, backDC, 0, 0, SRCCOPY);
    }
    cleanup();
}

void MainLoop::draw() {
    RECT r = {0, 0, width, height};
    FillRect(backDC, &r, (HBRUSH)(COLOR_WINDOW + 1));
    TextOutW(backDC, 100, 100, L"Double buffering + DwmFlush", 30);
}

void MainLoop::cleanup() {
    DeleteObject(backBitmap);
    DeleteDC(backDC);
    ReleaseDC(hwnd, hdc);
}

LRESULT CALLBACK MainLoop::staticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainLoop* pThis = nullptr;

    if (msg == WM_NCCREATE) {
        auto pcs = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = static_cast<MainLoop*>(pcs->lpCreateParams);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
    } else {
        pThis = reinterpret_cast<MainLoop*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    return pThis ? pThis->instanceWndProc(hwnd, msg, wParam, lParam)
                 : DefWindowProc(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MainLoop::instanceWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DESTROY)
        PostQuitMessage(0);
    return DefWindowProc(hwnd, msg, wParam, lParam);
}
