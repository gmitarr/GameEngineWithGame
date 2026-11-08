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
#pragma once
/* INCLUDES ***************************************************************************************/
#include "IDrawable.h"
#include "Window.h"
/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

namespace GGengine
{
    class GGENGINE_API Hypercraft : public IDrawable
    {
    public:
        Hypercraft(Graphics&, Window&);

        VOID Update() noexcept;
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        Window& m_window;
        DirectX::XMFLOAT3 m_rotation = {0.55f, -1.0f, 0.35f};
        POINT m_lastMousePosition = {};
        float m_depth = 20.0f;
        bool m_hasLastMousePosition = false;
    };
}