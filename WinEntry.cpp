#include "Window.h"
#include "Graphics.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{

    Window Window(L"First VSCode Window", hInstance);
    Window.RegisterNewClass();
    Window.CallWindow(nCmdShow);

    GGengine::Graphics graphics(Window.GetHWND());

    // Run the message loop.

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {

        // If there are Window messages then process them.
        if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) // run this and check if there is a message
        {
            // translate and send message
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
        }
    }

    return 0;
}
