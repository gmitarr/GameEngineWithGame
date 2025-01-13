/***************************************************************************************************
 * (c) Olympus Youtube
 **************************************************************************************************/
/**
 @addtogroup GGengine
 @{
 @file       .h

 Enter short description here.

 Enter detailed description here.
 * @}
 ***************************************************************************************************/
#pragma once

/* INCLUDES ***************************************************************************************/
#include "pch.h"
#include "Graphics.h"

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

class GGENGINE_API Window
{

public:
    Window(const std::wstring &CLASS_NAME, HINSTANCE hInstance) : m_CLASS_NAME(CLASS_NAME), m_hInstance(hInstance) {}
    ~Window()
    {
        delete m_mousePosition;
    }

    virtual VOID RegisterNewClass();
    virtual INT CallWindow(INT nCmdShow);
    HWND GetHWND() const { return m_hwnd; }
    LPPOINT GetMousePosition() const { return m_mousePosition; }
    VOID SetMousePosition(LPPOINT p) { *m_mousePosition = *p; }

private:
    std::wstring m_CLASS_NAME = L"Default Window Name";
    HINSTANCE m_hInstance;
    HWND m_hwnd;
    LPPOINT m_mousePosition = new POINT;


    // Alternatively, you can use a friend declaration
    // friend LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

/* PROTOTYPES *************************************************************************************/
