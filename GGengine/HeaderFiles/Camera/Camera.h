#pragma once

#include "pch.h"
#include <DirectXMath.h>

class Window;

namespace GGengine
{
    class GGENGINE_API Camera
    {
    public:
        Camera(Window& window) noexcept;

        void Update(float deltaTime) noexcept;
        void Follow(const DirectX::XMFLOAT3& targetPosition, float targetYaw) noexcept;
        DirectX::XMMATRIX GetViewMatrix() const noexcept;
        DirectX::XMFLOAT3 GetPosition() const noexcept { return m_position; }
        void SetPosition(const DirectX::XMFLOAT3& position) noexcept { m_position = position; }
        float GetYaw() const noexcept { return m_yaw; }
        float GetPitch() const noexcept { return m_pitch; }

    private:
        Window& m_window;
        DirectX::XMFLOAT3 m_position = {0.0f, 2.0f, -5.0f};
        float m_yaw = 0.0f;
        float m_pitch = 0.0f;
        POINT m_lastMousePosition = {};
        bool m_hasLastMousePosition = false;
        DirectX::XMFLOAT3 m_followTarget = {};
        float m_followYaw = 0.0f;
        bool m_isFollowing = false;
    };
}
