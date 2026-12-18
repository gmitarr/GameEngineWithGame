#include "Fog.h"

namespace GGengine
{
    Fog::Fog(Graphics& graphics)
        : m_graphics(graphics),
          m_data{{0.35f, 0.65f, 0.95f, 1.0f}, 0.0f, 500.0f, 0.0f, 0.0f},
          m_buffer(graphics, m_data, 2u)
    {
    }

    FogWeather Fog::GetWeather() const noexcept
    {
        return m_weather;
    }

    void Fog::SetWeather(FogWeather weather) noexcept
    {
        m_weather = weather;
        switch (weather)
        {
        case FogWeather::Clear:
            m_data = {{0.35f, 0.65f, 0.95f, 1.0f}, 0.0f, 500.0f, 0.0f, 0.0f};
            break;
        case FogWeather::Mist:
            m_data = {{0.56f, 0.67f, 0.73f, 1.0f}, 24.0f, 190.0f, 1.0f, 0.0f};
            break;
        case FogWeather::DenseFog:
            m_data = {{0.66f, 0.70f, 0.72f, 1.0f}, 5.0f, 65.0f, 1.0f, 0.0f};
            break;
        }
        m_buffer.Update(m_graphics, m_data);
    }

    const DirectX::XMFLOAT4& Fog::GetColor() const noexcept
    {
        return m_data.color;
    }

    void Fog::Bind() noexcept
    {
        m_buffer.Bind(m_graphics);
    }
}