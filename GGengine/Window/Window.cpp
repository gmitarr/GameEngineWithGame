/***************************************************************************************************
 * (c) Technische Hochschule Ulm, Prittwitzstraße 10, 89075 Ulm
 **************************************************************************************************/
/**
@addtogroup Gruppe 2
@{
@file       Xxxxx.cpp

Enter short description here.

For a detailed description see the detailed description in @ref Xxxxx.h

* @}
***************************************************************************************************/

/* INCLUDES ***************************************************************************************/
#include "Window.h"

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/

/**************************************************************************************************/

// Predefinition
// Needs to be global
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);


/**************************************************************************************************/

VOID Window::RegisterNewClass()
{
    // Register the window class.

    WNDCLASS wc = {};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = m_hInstance;
    wc.lpszClassName = m_CLASS_NAME.c_str();

    RegisterClass(&wc);
}
/**************************************************************************************************/

INT Window::CallWindow(INT nCmdShow)
{
    m_hwnd = CreateWindowEx(
        0,                           // Optional window styles.
        m_CLASS_NAME.c_str(),        // Window class
        L"Learn to Program Windows", // Window text
        WS_OVERLAPPEDWINDOW,         // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,

        NULL,        // Parent window
        NULL,        // Menu
        m_hInstance, // Instance handle
        NULL         // Additional application data
    );

    if (m_hwnd == NULL)
    {
        return 0;
    }

    SetWindowLongPtr(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

    ShowWindow(m_hwnd, nCmdShow);

    return 1;
}
/**************************************************************************************************/

// Global Function
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    /**
     * Unlike static_cast, but like const_cast, the reinterpret_cast expression does not compile to any CPU instructions
     * (except when converting between integers and pointers, or between pointers on obscure architectures where pointer representation depends on its type).
     * It is primarily a compile-time directive which instructs the compiler to treat <expression> as if it had the type <target-type>.
     * reinterpret_cast< target-type >( expression )
     *
     */
    Window *pWindow = reinterpret_cast<Window *>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Set the color of the window (e.g., light blue)
        HBRUSH hBrush = CreateSolidBrush(RGB(173, 216, 230)); // Light blue color
        FillRect(hdc, &ps.rcPaint, hBrush);
        DeleteObject(hBrush);

        EndPaint(hwnd, &ps);
    }
        return 0;

    case WM_MOUSEMOVE:
        if (pWindow)
        {
            // POINT p;
            LPPOINT p = new POINT;
            GetCursorPos(p); // Get the cursor position in screen coordinates
            ScreenToClient(hwnd, p); // Convert the screen coordinates to client coordinates
            pWindow->SetMousePosition(p); // Update the mouse position in the Window instance

            // Print the mouse position
            // std::cout << "Mouse Position: (" << p->x << ", " << p->y << ")" << std::endl;
            
            delete p;
        }
        return 0;

    case WM_MOUSEWHEEL:
    {
        if (pWindow)
        {
            // Get the wheel delta value
            int wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
            pWindow->AddMouseWheelDelta(wheelDelta);
            // Adjust the zoom level based on the wheel delta
            float zoomLevel = pWindow->GetZoomLevel();
            zoomLevel += wheelDelta / 120.0f; // Adjust the zoom level increment as needed
            pWindow->SetZoomLevel(zoomLevel);
        }
        return 0;
    }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/