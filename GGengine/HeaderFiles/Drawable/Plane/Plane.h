#pragma once

#include "IDrawable.h"

namespace GGengine
{
    class GGENGINE_API Plane : public IDrawable
    {
    public:
        Plane(Graphics& graphics, float size = 200.0f);
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        float m_y = -3.5f;
    };
}
