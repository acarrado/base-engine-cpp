#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "main_loop.h" 

std::string getNow() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t in_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm buf{};
    localtime_s(&buf, &in_time_t);

    std::ostringstream oss;
    oss << std::put_time(&buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void startMessage() {
#ifdef _DEBUG
    std::cout << getNow() << " - Start (Debug)\n";
#else
    std::cout << getNow() << " - Start (Release)\n";
#endif
}

void endMessage() {
    std::cout << getNow() << " - End\n";
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    startMessage();

    MainLoop window(hInstance);
    wchar_t title[] = L"Test App";
    if (window.create(title, 800, 600))
        window.run();

    endMessage();
    return 0;
}
