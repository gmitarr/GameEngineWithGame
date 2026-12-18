#include "Rain.h"

#include "IndexBuffer.h"
#include "InputLayout.h"
#include "PixelShader.h"
#include "Topology.h"
#include "TransformCbuf.h"
#include "VertexShader.h"

#include <algorithm>
#include <random>

namespace GGengine
{
    Rain::Rain(Graphics& graphics)
        : m_graphics(graphics)
    {
        constexpr unsigned int dropCount = 300;
        constexpr float areaRadius = 24.0f;
        constexpr float topHeight = 32.0f;
        constexpr float rainColor = 0.78f;

        std::mt19937 randomEngine(std::random_device{}());
        std::uniform_real_distribution<float> horizontal(-areaRadius, areaRadius);
        std::uniform_real_distribution<float> vertical(-2.0f, topHeight);

        std::vector<unsigned short> indices;
        indices.reserve(dropCount * 2);
        m_drops.reserve(dropCount);
        m_vertices.reserve(dropCount * 2);
        for (unsigned int index = 0; index < dropCount; ++index)
        {
            m_drops.push_back({horizontal(randomEngine), vertical(randomEngine), horizontal(randomEngine)});
            m_vertices.push_back({{}, {rainColor, rainColor + 0.08f, 0.95f}});
            m_vertices.push_back({{}, {rainColor, rainColor + 0.08f, 0.95f}});
            indices.push_back(static_cast<unsigned short>(index * 2));
            indices.push_back(static_cast<unsigned short>(index * 2 + 1));
        }

        auto vertexBuffer = std::make_unique<VertexBuffer>(graphics, m_vertices, true);
        m_vertexBuffer = vertexBuffer.get();
        AddBind(std::move(vertexBuffer));
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

        auto vertexShader = std::make_unique<VertexShader>(graphics, L"/Shaders/RainVertexShader.cso");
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

        Update(m_cameraPosition, 0.0f);
    }

    void Rain::Update(const DirectX::XMFLOAT3& cameraPosition, float deltaTime) noexcept
    {
        constexpr float fallSpeed = 24.0f;
        constexpr float wrapHeight = 34.0f;
        constexpr float streakLength = 0.9f;

        m_cameraPosition = cameraPosition;
        const float frameTime = std::clamp(deltaTime, 0.0f, 0.1f);
        for (std::size_t index = 0; index < m_drops.size(); ++index)
        {
            auto& drop = m_drops[index];
            drop.y -= fallSpeed * frameTime;
            if (drop.y < -2.0f)
                drop.y += wrapHeight;

            m_vertices[index * 2].position = {drop.x, drop.y + streakLength, drop.z};
            m_vertices[index * 2 + 1].position = {drop.x - 0.12f, drop.y, drop.z};
        }
        m_vertexBuffer->Update(m_graphics, m_vertices);
    }

    DirectX::XMMATRIX Rain::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixTranslation(m_cameraPosition.x, m_cameraPosition.y, m_cameraPosition.z);
    }
}