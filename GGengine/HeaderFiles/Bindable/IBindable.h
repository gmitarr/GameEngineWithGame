/***************************************************************************************************
 * (c) Gmitar / Chilly Youtube / Olympus Youtube
 **************************************************************************************************/
 /**
 @addtogroup GGengine
 @{
 @file       .h

 Enter short description here.

 Enter detailed description here.
 * @}
 ***************************************************************************************************/
#ifndef IBINDABLE_H
#define IBINDABLE_H
 /* INCLUDES ***************************************************************************************/
#include "Graphics.h"
#include <vector>

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

// using namespace GGengine;
namespace GGengine {

class IBindable 
{
    public:
        virtual VOID Bind(Graphics &graphics) noexcept = 0;
        virtual ~IBindable() = default;

        protected:
            static ID3D11DeviceContext *GetContext(Graphics &graphics) noexcept { return graphics.m_pContext.Get(); }
            static ID3D11Device *GetDevice(Graphics &graphics) noexcept { return graphics.m_pDevice.Get(); }
};

// global variable for finding the executable path
// std::wstring FindExePath()
// {
//     // DYNAMIC PATH TESTING
//     // Get the path to the executable
//     wchar_t exePath[MAX_PATH];
//     GetModuleFileName(NULL, exePath, MAX_PATH);

//     // Remove the executable name to get the directory
//     std::wstring exeDir(exePath);
//     exeDir = exeDir.substr(0, exeDir.find_last_of(L"\\"));

//     return exeDir;
// }
}
/* PROTOTYPES *************************************************************************************/

#endif // IBINDABLE_H
