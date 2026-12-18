#pragma once

#include "Fog.h"
#include "Graphics.h"

namespace GGengine
{
    class IDrawable;
    class Mesh;
    class Plane;
}

namespace App
{
    class SettingsHandler
    {
    public:
        explicit SettingsHandler(GGengine::Graphics& graphics) noexcept;

        bool IsAntiAliasingEnabled() const noexcept;
        bool IsAntiAliasingSupported() const noexcept;
        bool SetAntiAliasingEnabled(bool enabled) noexcept;

        bool IsVSyncEnabled() const noexcept;
        void SetVSyncEnabled(bool enabled) noexcept;

        bool IsCollisionEnabled() const noexcept;
        void SetCollisionEnabled(bool enabled) noexcept;
        void ActivateCollision(DirectX::XMFLOAT3& position, float radius,
                      const GGengine::Mesh& firstHouse,
                      const GGengine::Mesh& secondHouse,
                      const GGengine::Plane& ground) const noexcept;

        bool AreColliderOutlinesVisible() const noexcept;
        void SetColliderOutlinesVisible(bool visible) noexcept;
        void ActivateColliderOutlines(const GGengine::IDrawable& firstHouse,
                          const GGengine::IDrawable& secondHouse,
                          const GGengine::IDrawable& craft) const noexcept;

        GGengine::FogWeather GetWeather() const noexcept;
        void SetWeather(GGengine::FogWeather weather) noexcept;
        const DirectX::XMFLOAT4& GetFogColor() const noexcept;
        void BindFog() noexcept;

        bool IsRainEnabled() const noexcept;
        void SetRainEnabled(bool enabled) noexcept;

    private:
        GGengine::Graphics& m_graphics;
        GGengine::Fog m_fog;
        bool m_antiAliasingEnabled = false;
        bool m_vSyncEnabled = true;
        bool m_collisionEnabled = true;
        bool m_colliderOutlinesVisible = true;
        bool m_rainEnabled = false;
    };
}