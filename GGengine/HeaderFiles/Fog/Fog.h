#pragma once

#include "ConstantBuffer.h"
#include "Graphics.h"

namespace GGengine
{
    enum class FogWeather : unsigned int
    {
        Clear,
        Mist,
        DenseFog
    };

    struct FogBufferData
    {
        DirectX::XMFLOAT4 color;
        float startDistance;
        float endDistance;
        float enabled;
        float padding;
    };

    class GGENGINE_API Fog
    {
    public:
        explicit Fog(Graphics& graphics);

        FogWeather GetWeather() const noexcept;
        void SetWeather(FogWeather weather) noexcept;
        const DirectX::XMFLOAT4& GetColor() const noexcept;
        void Bind() noexcept;

    private:
        Graphics& m_graphics;
        FogBufferData m_data{};
        PixelConstantBuffer<FogBufferData> m_buffer;
        FogWeather m_weather = FogWeather::Clear;
    };
}