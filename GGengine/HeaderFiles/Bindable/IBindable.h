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
#include "ErrorHandler.h"
// #include <memory>
// #include <string>


/** includes from Graphics */
#include <d3d11.h>
#include <d3dcompiler.h>
#include <stdexcept>
#include <wrl.h>
#include <cmath>
#include <DirectXMath.h>
// Private libraries
#include "pch.h"
#include "Window.h"
#include "ErrorHandler.h"
/***************************************************************************************/

#include "Window.h" // Include the Window header file

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DCompiler.lib")

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

// using namespace GGengine;
namespace GGengine {

class GGENGINE_API IBindable 
{
    public:
        virtual VOID Bind(Graphics &graphics) noexcept = 0;
        virtual ~IBindable() = default;

        protected:
            static ID3D11DeviceContext *GetContext(Graphics &graphics) noexcept { return graphics.m_pContext.Get(); }
            static ID3D11Device *GetDevice(Graphics &graphics) noexcept { return graphics.m_pDevice.Get(); }
};

}


/* PROTOTYPES *************************************************************************************/

#endif // IBINDABLE_H
