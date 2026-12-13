#include "ColliderOutline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "InputLayout.h"
#include "Topology.h"
#include "TransformCbuf.h"
#include <cmath>

namespace
{
    constexpr unsigned short sphereSegments = 48;

    std::vector<DirectX::XMFLOAT3> SpherePositions()
    {
        std::vector<DirectX::XMFLOAT3> positions;
        for (unsigned short ring = 0; ring < 3; ++ring)
        {
            for (unsigned short segment = 0; segment < sphereSegments; ++segment)
            {
                const float angle = DirectX::XM_2PI * segment / sphereSegments;
                const float cosine = std::cos(angle);
                const float sine = std::sin(angle);
                positions.push_back(ring == 0 ? DirectX::XMFLOAT3{cosine, sine, 0.0f}
                    : ring == 1 ? DirectX::XMFLOAT3{cosine, 0.0f, sine}
                                : DirectX::XMFLOAT3{0.0f, cosine, sine});
            }
        }
        return positions;
    }

    std::vector<unsigned short> SphereIndices()
    {
        std::vector<unsigned short> indices;
        for (unsigned short ring = 0; ring < 3; ++ring)
        {
            for (unsigned short segment = 0; segment < sphereSegments; ++segment)
            {
                indices.push_back(static_cast<unsigned short>(ring * sphereSegments + segment));
                indices.push_back(static_cast<unsigned short>(ring * sphereSegments + (segment + 1) % sphereSegments));
            }
        }
        return indices;
    }
}

namespace GGengine
{
    ColliderOutline::ColliderOutline(Graphics& graphics,
                                   const std::vector<DirectX::XMFLOAT3>& positions,
                                   const std::vector<unsigned short>& indices)
    {
        struct Vertex
        {
            DirectX::XMFLOAT3 position;
            DirectX::XMFLOAT3 color;
        };

        std::vector<Vertex> vertices;
        vertices.reserve(positions.size());
        for (const auto& position : positions)
            vertices.push_back({position, {0.0f, 1.0f, 0.0f}});

        AddBind(std::make_unique<VertexBuffer>(graphics, vertices));
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));
        auto vertexShader = std::make_unique<VertexShader>(graphics, L"/Shaders/VertexShader_HYPERCRAFT.cso");
        auto bytecode = vertexShader->GetBytecode();
        AddBind(std::move(vertexShader));
        AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/PixelShader_HYPERCRAFT.cso"));
        const std::vector<D3D11_INPUT_ELEMENT_DESC> layout = {
            {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };
        AddBind(std::make_unique<InputLayout>(graphics, layout, bytecode.Get()));
        AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_LINELIST));
        AddBind(std::make_unique<TransformCbuf>(graphics, *this));
    }

    BoxColliderOutline::BoxColliderOutline(Graphics& graphics, const IDrawable& object,
                                           const DirectX::XMFLOAT3& center, const DirectX::XMFLOAT3& halfSize)
        : ColliderOutline(graphics,
              {{-1.0f, -1.0f, -1.0f}, {1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, -1.0f}, {-1.0f, 1.0f, -1.0f},
               {-1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f}},
              {0, 1, 1, 2, 2, 3, 3, 0, 4, 5, 5, 6, 6, 7, 7, 4, 0, 4, 1, 5, 2, 6, 3, 7}),
          m_object(object), m_center(center), m_halfSize(halfSize)
    {
    }

    DirectX::XMMATRIX BoxColliderOutline::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixScaling(m_halfSize.x, m_halfSize.y, m_halfSize.z) *
               DirectX::XMMatrixTranslation(m_center.x, m_center.y, m_center.z) *
               m_object.GetTransformXM();
    }

    SphereColliderOutline::SphereColliderOutline(Graphics& graphics,
                                                 const IDrawable& object, float radius)
        : ColliderOutline(graphics, SpherePositions(), SphereIndices()), m_object(object), m_radius(radius)
    {
    }

    DirectX::XMMATRIX SphereColliderOutline::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixScaling(m_radius, m_radius, m_radius) *
               DirectX::XMMatrixTranslationFromVector(m_object.GetTransformXM().r[3]);
    }
}