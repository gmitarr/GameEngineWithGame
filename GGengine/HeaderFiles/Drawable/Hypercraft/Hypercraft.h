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

        VOID Update(float deltaTime) noexcept;
        void SetPose(const DirectX::XMFLOAT3& position, float pitch, float yaw) noexcept;
        DirectX::XMMATRIX GetTransformXM() const noexcept override;
        DirectX::XMFLOAT3 GetPosition() const noexcept;
        float GetYaw() const noexcept { return m_rotation.y; }

    private:
        Window& m_window;
        DirectX::XMFLOAT3 m_rotation = {0.55f, -1.0f, 0.35f};
        DirectX::XMFLOAT3 m_position = {};
        POINT m_lastMousePosition = {};
        float m_depth = 5.0f;
        bool m_hasLastMousePosition = false;
    };
}