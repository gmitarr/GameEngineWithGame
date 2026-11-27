#pragma once

#include "Mesh.h"

namespace App
{
    class SceneLighting
    {
    public:
        const GGengine::MeshLightData& Sunlight() const noexcept
        {
            return m_sunlight;
        }

        const GGengine::MeshLightData& UnlitSky() const noexcept
        {
            return m_unlitSky;
        }

    private:
        GGengine::MeshLightData m_sunlight{
            {0.35f, 0.85f, -0.4f, 0.2f},
            {1.0f, 0.94f, 0.78f, 1.0f}
        };

        GGengine::MeshLightData m_unlitSky{
            {0.0f, 1.0f, 0.0f, 1.0f},
            {1.0f, 1.0f, 1.0f, 0.0f}
        };
    };
}