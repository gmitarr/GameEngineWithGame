


#include "TransformCbuf.h"



namespace GGengine
{
    TransformCbuf::TransformCbuf(Graphics &graphics, const IDrawable &parent) : m_VertexConstantBuffer(graphics), m_parent(parent)
    {}

    VOID TransformCbuf::Bind(Graphics &graphics) noexcept
    {
        m_VertexConstantBuffer.Update(graphics, DirectX::XMMatrixTranspose(m_parent.GetTransformXM() * graphics.GetView() * graphics.GetProjection()));
        m_VertexConstantBuffer.Bind(graphics);
    }
}