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

class GGENGINE_API Window {

    public:

    Window(const std::wstring& CLASS_NAME, HINSTANCE hInstance) : m_CLASS_NAME(CLASS_NAME), m_hInstance(hInstance) {}
    ~Window();

    virtual VOID RegisterNewClass();
    virtual INT CallWindow(INT nCmdShow);
    HWND GetHWND() const { return m_hwnd; }

    private:

    std::wstring m_CLASS_NAME = L"Default Window Name";
    HINSTANCE m_hInstance;
    HWND m_hwnd;

};


/* PROTOTYPES *************************************************************************************/

