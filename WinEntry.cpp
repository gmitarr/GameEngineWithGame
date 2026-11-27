#include "Window.h"
#include "Graphics.h"
#include <math.h>
#include "App.hpp"


#include "Box.h"



// PREDECLERATIONS
VOID TriangleExample(GGengine::Graphics *graphics, int *i);
VOID HexagonWithoutIndicesExample(GGengine::Graphics *graphics, int *i);
VOID HexagonWithIndicesExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition);
VOID CubeExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition, Window *window);
// PREDECLERATIONS

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Window window(L"First VSCode Window", hInstance);
    window.RegisterNewClass();
    window.CallWindow(nCmdShow);

    GGengine::Graphics graphics(window.GetHWND(), &window);
    App::Game game(window);
    game.Start();

    // std::vector<std::unique_ptr<GGengine::Box>> boxes;

    // std::mt19937 rng(std::random_device{} () );
    // std::uniform_real_distribution<float> adist(0.0f, 3.1415f * 2.0f);
    // std::uniform_real_distribution<float> ddist(0.0f, 3.1415f * 2.0f);
    // std::uniform_real_distribution<float> odist(0.0f, 3.1415f * 0.3f);
    // std::uniform_real_distribution<float> rdist(6.0f, 20.0f);
    //
    // for(auto i=0; i<80; i++)
    // {
    //     boxes.push_back(std::make_unique<GGengine::Box>
    //         (graphics, rng, adist, ddist, odist, rdist)
    //     );
    //     graphics.SetProjection(DirectX::XMMatrixPerspectiveLH( 1.0f,3.0f / 4.0f,0.5f,40.0f ));
    // }

    // Run the message loop.

    MSG msg = {0};
    int *i = new int; // Allocate memory for the integer and initialize it to 0
    *i = 0;           // Set the value of the integer to 0
    // while (GetMessage(&msg, NULL, 0, 0) > 0) // old code

    while (msg.message != WM_QUIT) // while the message is not WM_QUIT
    {

        // If there are Window messages then process them.
        if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) // run this and check if there is a message
        {
            // translate and send message
            TranslateMessage(&msg);
            DispatchMessage(&msg); // This calls WindowProc
        }
        else
        {

            // auto dt = 0.005f;
            // graphics.ClearBuffer(0.0f, 0.0f, 0.0f);

            game.DoFrame();
            // for( auto &b : boxes)
            // {
            //     b->Update(dt);
            //     b->Draw(graphics);
            // }
            // graphics.EndFrame();
            // TriangleExample(&graphics, i);
            // HexagonWithoutIndicesExample(&graphics, i);
            //HexagonWithIndicesExample(&graphics, i, window.GetMousePosition());
            // CubeExample(&graphics, i, window.GetMousePosition(), &window);
        }
    }

    delete i; // Deallocate the memory for the integer

    CoUninitialize();
    return 0;
}

// EXAMPLE CODE
void TriangleExample(GGengine::Graphics *graphics, int *i)
{

    if (*i <= 10000)
    {
        float speed = 0.1f;
        float amplitude = 0.1f;

        // Calculate a slow offset using a sine wave
        float slowOffset = sin(*i * speed) * amplitude;  // Adjust speed and amplitude
        float slowOffset2 = cos(*i * speed) * amplitude; // Adjust speed and amplitude
        float slowOffset3 = cos(*i * speed) * amplitude; // Adjust speed and amplitude
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);         // Clear to black
        graphics->DrawTestTriangle(slowOffset, slowOffset2, slowOffset3);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID HexagonWithoutIndicesExample(GGengine::Graphics *graphics, int *i)
{
    if (*i <= 10000)
    {
        float speed = 0.1f;
        float amplitude = 0.1f;

        // Calculate a slow offset using a sine wave
        float slowOffset = sin(*i * speed) * amplitude; // Adjust speed and amplitude
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);        // Clear to black
        graphics->DrawTestHexagonWithoutIndices(slowOffset);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID HexagonWithIndicesExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition)
{
    if (*i <= 10000)
    {
        float speed = 0.05f;
        float offset = 0.25f;
        float amplitude = 0.25f;
        float angle = sin(*i * speed) * amplitude + offset; // Calculate the rotation angle
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);            // Clear to black
        graphics->DrawTestHexagonWithIndices(angle, MousePosition);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID CubeExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition, Window *window)
{
    float speed = 0.01f;
    float amplitude = 1.0f;

    LPPOINT SecondCubePosition = new POINT;
    // Es müssen die Maus Koordinaten übergeben werden (die Daten unten sind die Mitte des Rects)
    // Die koordinaten werden normiert
    SecondCubePosition->x = 725; // Use LONG values
    SecondCubePosition->y = 400; // Use LONG values
    // Calculate a slow offset using a sine wave
    float slowOffset = *i * speed * amplitude; // Adjust speed and amplitude
    //graphics->ClearBuffer(0.0f, 0.0f, 0.0f);   // Clear to black
    graphics->DrawTestCube(slowOffset, MousePosition, window->GetZoomLevel());
    graphics->DrawTestCube(slowOffset, SecondCubePosition, 5.0f);
    graphics->EndFrame();
    (*i)++;
    delete SecondCubePosition;
}

