#include "Plane.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "InputLayout.h"
#include "Topology.h"
#include "TransformCbuf.h"

namespace GGengine
{
    Plane::Plane(Graphics& graphics, float size)
    {
        struct Vertex
        {
            float position[3];
            float texcoord[2];
            float normal[3];
        };

        const float halfSize = size * 0.5f;
        const Vertex vertices[] =
        {
            {{-halfSize, 0.0f, -halfSize}, {0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
            {{ halfSize, 0.0f, -halfSize}, {1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
            {{-halfSize, 0.0f,  halfSize}, {0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
            {{ halfSize, 0.0f,  halfSize}, {1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
        };

        const std::vector<Vertex> vertexList(std::begin(vertices), std::end(vertices));
        const std::vector<unsigned short> indices =
        {
            0, 2, 1,
            1, 2, 3
        };

        AddBind(std::make_unique<VertexBuffer>(graphics, vertexList));
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

        auto pvs = std::make_unique<VertexShader>(graphics, L"/Shaders/MeshVertexShader.cso");
        auto pvsbc = pvs->GetBytecode();
        AddBind(std::move(pvs));
        AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/PlanePixelShader.cso"));

        const std::vector<D3D11_INPUT_ELEMENT_DESC> layout =
        {
            {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Texcoord", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Normal", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };

        AddBind(std::make_unique<InputLayout>(graphics, layout, pvsbc.Get()));
        AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
        AddBind(std::make_unique<TransformCbuf>(graphics, *this));
    }

    DirectX::XMMATRIX Plane::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixTranslation(0.0f, m_y, 0.0f);
    }
}
