#include "Camera.h"
#include "Window.h"

namespace GGengine
{
    Camera::Camera(Window& window) noexcept : m_window(window)
    {
    }

    void Camera::Update(float deltaTime) noexcept
    {
        LPPOINT mousePosition = m_window.GetMousePosition();
        if (!m_hasLastMousePosition)
        {
            m_lastMousePosition = *mousePosition;
            m_hasLastMousePosition = true;
        }

        if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
        {
            const float sensitivity = 0.005f;
            m_yaw += (mousePosition->x - m_lastMousePosition.x) * sensitivity;
            m_pitch -= (mousePosition->y - m_lastMousePosition.y) * sensitivity;

            constexpr float pitchLimit = 1.5533430342749532f;
            m_pitch = DirectX::XMMin(pitchLimit, DirectX::XMMax(-pitchLimit, m_pitch));
        }

        m_lastMousePosition = *mousePosition;

        const float cosPitch = cosf(m_pitch);
        const DirectX::XMVECTOR forward = DirectX::XMVector3Normalize(DirectX::XMVectorSet(
            sinf(m_yaw) * cosPitch,
            sinf(m_pitch),
            cosf(m_yaw) * cosPitch,
            0.0f));
        const DirectX::XMVECTOR right = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(
            DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), forward));

        float speed = 8.0f;
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
            speed *= 3.0f;

        DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&m_position);
        const float movement = speed * deltaTime;

        if (GetAsyncKeyState('W') & 0x8000)
            position = DirectX::XMVectorAdd(position, DirectX::XMVectorScale(forward, movement));
        if (GetAsyncKeyState('S') & 0x8000)
            position = DirectX::XMVectorSubtract(position, DirectX::XMVectorScale(forward, movement));
        if (GetAsyncKeyState('D') & 0x8000)
            position = DirectX::XMVectorAdd(position, DirectX::XMVectorScale(right, movement));
        if (GetAsyncKeyState('A') & 0x8000)
            position = DirectX::XMVectorSubtract(position, DirectX::XMVectorScale(right, movement));

        DirectX::XMStoreFloat3(&m_position, position);
    }

    void Camera::Follow(const DirectX::XMFLOAT3& targetPosition, float targetYaw) noexcept
    {
        m_followTarget = targetPosition;
        m_followYaw = targetYaw;
        m_isFollowing = true;
    }

    DirectX::XMMATRIX Camera::GetViewMatrix() const noexcept
    {
        if (m_isFollowing)
        {
            constexpr float followDistance = 8.0f;
            const float cosPitch = cosf(m_pitch);
            const DirectX::XMVECTOR forward = DirectX::XMVectorSet(
                sinf(m_followYaw) * cosPitch, sinf(m_pitch), cosf(m_followYaw) * cosPitch, 0.0f);
            const DirectX::XMVECTOR targetPosition = DirectX::XMLoadFloat3(&m_followTarget);
            const DirectX::XMVECTOR cameraPosition = DirectX::XMVectorAdd(
                DirectX::XMVectorSubtract(targetPosition, DirectX::XMVectorScale(forward, followDistance)),
                DirectX::XMVectorSet(0.0f, 2.0f, 0.0f, 0.0f));
            const DirectX::XMVECTOR target = DirectX::XMVectorAdd(
                targetPosition, DirectX::XMVectorScale(forward, 4.0f));

            return DirectX::XMMatrixLookAtLH(
                cameraPosition,
                target,
                DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
        }

        const float cosPitch = cosf(m_pitch);
        const DirectX::XMVECTOR forward = DirectX::XMVector3Normalize(DirectX::XMVectorSet(
            sinf(m_yaw) * cosPitch,
            sinf(m_pitch),
            cosf(m_yaw) * cosPitch,
            0.0f));
        const DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&m_position);
        const DirectX::XMVECTOR target = DirectX::XMVectorAdd(position, forward);

        return DirectX::XMMatrixLookAtLH(
            position,
            target,
            DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    }
}
