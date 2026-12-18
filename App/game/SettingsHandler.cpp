#include "SettingsHandler.h"
#include "Collision.h"
#include "IDrawable.h"
#include "Mesh.h"
#include "Plane.h"

namespace App
{
    SettingsHandler::SettingsHandler(GGengine::Graphics& graphics) noexcept
        : m_graphics(graphics),
                    m_fog(graphics),
          m_antiAliasingEnabled(graphics.IsAntiAliasingEnabled()),
          m_vSyncEnabled(graphics.IsVSyncEnabled())
    {
                m_fog.SetWeather(GGengine::FogWeather::DenseFog);
    }

    bool SettingsHandler::IsAntiAliasingEnabled() const noexcept
    {
        return m_antiAliasingEnabled;
    }

    bool SettingsHandler::IsAntiAliasingSupported() const noexcept
    {
        return m_graphics.IsAntiAliasingSupported();
    }

    bool SettingsHandler::SetAntiAliasingEnabled(bool enabled) noexcept
    {
        if (!m_graphics.SetAntiAliasingEnabled(enabled))
            return false;

        m_antiAliasingEnabled = enabled;
        return true;
    }

    bool SettingsHandler::IsVSyncEnabled() const noexcept
    {
        return m_vSyncEnabled;
    }

    void SettingsHandler::SetVSyncEnabled(bool enabled) noexcept
    {
        m_graphics.SetVSyncEnabled(enabled);
        m_vSyncEnabled = enabled;
    }

    bool SettingsHandler::IsCollisionEnabled() const noexcept
    {
        return m_collisionEnabled;
    }

    void SettingsHandler::SetCollisionEnabled(bool enabled) noexcept
    {
        m_collisionEnabled = enabled;
    }

    void SettingsHandler::ActivateCollision(DirectX::XMFLOAT3& position, float radius,
                                            const GGengine::Mesh& firstHouse,
                                            const GGengine::Mesh& secondHouse,
                                            const GGengine::Plane& ground) const noexcept
    {
        if (!m_collisionEnabled)
            return;

        const auto& firstBounds = firstHouse.GetLocalBounds();
        const auto& secondBounds = secondHouse.GetLocalBounds();
        GGengine::ResolveSphereBoxCollision(position, radius, firstBounds.center, firstBounds.halfSize,
                                            firstHouse.GetTransformXM());
        GGengine::ResolveSphereBoxCollision(position, radius, secondBounds.center, secondBounds.halfSize,
                                            secondHouse.GetTransformXM());
        GGengine::ResolveSphereGroundCollision(position, radius, ground.GetHeight(), ground.GetHalfSize());
    }

    bool SettingsHandler::AreColliderOutlinesVisible() const noexcept
    {
        return m_colliderOutlinesVisible;
    }

    void SettingsHandler::SetColliderOutlinesVisible(bool visible) noexcept
    {
        m_colliderOutlinesVisible = visible;
    }

    GGengine::FogWeather SettingsHandler::GetWeather() const noexcept
    {
        return m_fog.GetWeather();
    }

    void SettingsHandler::SetWeather(GGengine::FogWeather weather) noexcept
    {
        m_fog.SetWeather(weather);
    }

    const DirectX::XMFLOAT4& SettingsHandler::GetFogColor() const noexcept
    {
        return m_fog.GetColor();
    }

    void SettingsHandler::BindFog() noexcept
    {
        m_fog.Bind();
    }

    bool SettingsHandler::IsRainEnabled() const noexcept
    {
        return m_rainEnabled;
    }

    void SettingsHandler::SetRainEnabled(bool enabled) noexcept
    {
        m_rainEnabled = enabled;
    }

    void SettingsHandler::ActivateColliderOutlines(const GGengine::IDrawable& firstHouse,
                                                   const GGengine::IDrawable& secondHouse,
                                                   const GGengine::IDrawable& craft) const noexcept
    {
        if (!m_colliderOutlinesVisible)
            return;

        firstHouse.Draw(m_graphics);
        secondHouse.Draw(m_graphics);
        craft.Draw(m_graphics);
    }
}