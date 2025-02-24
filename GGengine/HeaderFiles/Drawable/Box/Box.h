




#include "Drawable.h"
#include "IndexBuffer.h"
#include "VertexBuffer.h"


class GGENGINE_API Box : public IDrawable 
{
    private:

    public:

    DirectX::XMMATRIX GetTransformXM() const noexcept;
}





















// #pragma once
// #include "Drawable.h"
// #include <DirectXMath.h>

// namespace GGengine
// {

// class Box : public Drawable
// {
// public:
//     Box(Graphics &graphics);
//     DirectX::XMMATRIX GetTransformXM() const noexcept override;

// private:
//     DirectX::XMFLOAT4X4 m_transform;
// };

// } // namespace GGengine
