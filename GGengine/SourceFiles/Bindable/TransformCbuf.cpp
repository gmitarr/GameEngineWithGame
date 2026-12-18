


#include "TransformCbuf.h"



namespace GGengine
{
    TransformCbuf::TransformCbuf(Graphics &graphics, const IDrawable &parent) : m_VertexConstantBuffer(graphics), m_parent(parent)
    {}

    VOID TransformCbuf::Bind(Graphics &graphics) noexcept
    {
        const DirectX::XMMATRIX model = m_parent.GetTransformXM();
        const DirectX::XMMATRIX view = graphics.GetView();
        const TransformData data = {
            DirectX::XMMatrixTranspose(model * view * graphics.GetProjection()),
            DirectX::XMMatrixTranspose(model * view)
        };
        m_VertexConstantBuffer.Update(graphics, data);
        m_VertexConstantBuffer.Bind(graphics);
    }
}