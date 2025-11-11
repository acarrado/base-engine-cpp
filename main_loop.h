#include <windows.h>

class MainLoop {
public:
    MainLoop(HINSTANCE hInstance) : hInstance(hInstance) {}
    ~MainLoop() {}

    bool create(wchar_t* title, int width, int height);
    void run();

private:
    HWND hwnd = nullptr;
    HINSTANCE hInstance = nullptr;
    HDC hdc = nullptr;
    HDC backDC = nullptr;
    HBITMAP backBitmap = nullptr;
    int width = 800, height = 600;

    static LRESULT CALLBACK staticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT CALLBACK instanceWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void draw();
    void cleanup();
};
