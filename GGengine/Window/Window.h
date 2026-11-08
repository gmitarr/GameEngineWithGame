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
    
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;


    virtual VOID RegisterNewClass();
    virtual INT CallWindow(INT nCmdShow);
    HWND GetHWND() const { return m_hwnd; }
    LPPOINT GetMousePosition() const { return m_mousePosition; }
    VOID SetMousePosition(LPPOINT p) { *m_mousePosition = *p; }
    float GetZoomLevel() const { return m_zoomLevel; }
    VOID SetZoomLevel(float zoomLevel) { m_zoomLevel = zoomLevel; }
    VOID AddMouseWheelDelta(INT delta) noexcept { m_mouseWheelDelta += delta; }
    INT TakeMouseWheelDelta() noexcept
    {
        const INT delta = m_mouseWheelDelta;
        m_mouseWheelDelta = 0;
        return delta;
    }

private:
    std::wstring m_CLASS_NAME = L"Default Window Name";
    HINSTANCE m_hInstance;
    HWND m_hwnd;
    LPPOINT m_mousePosition = new POINT{};
    float m_zoomLevel = 3.0f; // Default zoom level
    INT m_mouseWheelDelta = 0;
    
};

/* PROTOTYPES *************************************************************************************/
