#include <windows.h>

int WINAPI WinMain(HINSTANCE hinstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    HWND hwnd = CreateWindow(
        "STATIC",
        "Janela minima",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 640, 480,
        NULL, NULL, hinstance, NULL);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0 && IsWindow(hwnd)){
        DispatchMessage(&msg);
    }
    return 0;
}
