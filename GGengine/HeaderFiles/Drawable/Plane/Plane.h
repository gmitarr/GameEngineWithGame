#pragma once

#include "IDrawable.h"
#include <string>

namespace GGengine
{
    class GGENGINE_API Plane : public IDrawable
    {
    public:
        Plane(Graphics& graphics, float size = 200.0f);
        Plane(Graphics& graphics, float size, const std::wstring& texturePath);
        DirectX::XMMATRIX GetTransformXM() const noexcept override;
        float GetHeight() const noexcept { return m_y; }
        float GetHalfSize() const noexcept { return m_halfSize; }

    private:
        float m_y = -3.5f;
        float m_halfSize;
    };
}
