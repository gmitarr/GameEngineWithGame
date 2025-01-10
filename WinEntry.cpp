#include "Window.h"
#include "Graphics.h"
#include <chrono>
#include <math.h>

// void TriangleExample(GGengine::Graphics *graphics)
// {
//     int i = 0;
//     if (i <= 10000)
//     {
//         float speed = 0.1f;
//         float amplitude = 0.1f;

//         // Calculate a slow offset using a sine wave
//         float slowOffset = sin(i * speed) * amplitude;  // Adjust speed and amplitude
//         float slowOffset2 = cos(i * speed) * amplitude; // Adjust speed and amplitude
//         float slowOffset3 = cos(i * speed) * amplitude; // Adjust speed and amplitude
//         graphics.ClearBuffer(0.0f, 0.0f, 0.0f);         // Clear to black
//         graphics.DrawTestTriangle(slowOffset, slowOffset2, slowOffset3);
//         graphics.EndFrame();
//         i++;
//     }
//     else
//     {
//         i = 0;
//     }
// }

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{

    Window Window(L"First VSCode Window", hInstance);
    Window.RegisterNewClass();
    Window.CallWindow(nCmdShow);

    GGengine::Graphics graphics(Window.GetHWND());

    // Run the message loop.

    MSG msg = {0};
    int i = 0;

    // while (GetMessage(&msg, NULL, 0, 0) > 0) // old code

    while (msg.message != WM_QUIT) // while the message is not WM_QUIT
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
            if (i <= 10000)
            {
                float speed = 0.1f;
                float amplitude = 0.1f;

                // Calculate a slow offset using a sine wave
                float slowOffset = sin(i * speed) * amplitude;  // Adjust speed and amplitude
                float slowOffset2 = cos(i * speed) * amplitude; // Adjust speed and amplitude
                float slowOffset3 = cos(i * speed) * amplitude; // Adjust speed and amplitude
                graphics.ClearBuffer(0.0f, 0.0f, 0.0f);         // Clear to black
                graphics.DrawTestTriangle(slowOffset, slowOffset2, slowOffset3);
                graphics.EndFrame();
                i++;
            }
            else
            {
                i = 0;
            }
        }
    }

    return 0;
}
