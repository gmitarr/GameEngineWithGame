#include "Rain.h"

#include "IndexBuffer.h"
#include "InputLayout.h"
#include "PixelShader.h"
#include "RasterizerState.h"
#include "Topology.h"
#include "TransformCbuf.h"
#include "VertexShader.h"

#include <algorithm>
#include <random>

namespace GGengine
{
    Rain::Rain(Graphics& graphics)
        : m_graphics(graphics), m_randomEngine(std::random_device{}())
    {
        constexpr unsigned int dropCount = 600;

        std::uniform_real_distribution<float> speed(31.0f, 64.0f);
        std::uniform_real_distribution<float> width(0.01f, 0.1f);
        std::uniform_real_distribution<float> length(0.45f, 1.25f);
        std::uniform_real_distribution<float> opacity(0.25f, 0.55f);

        std::vector<unsigned short> indices;
        indices.reserve(dropCount * 6);
        m_drops.reserve(dropCount);
        m_vertices.resize(dropCount * 4);
        for (unsigned int index = 0; index < dropCount; ++index)
        {
            m_drops.push_back({0.0f, 0.0f, 0.0f, speed(m_randomEngine), width(m_randomEngine),
                               length(m_randomEngine), opacity(m_randomEngine)});
            const auto base = static_cast<unsigned short>(index * 4);
            indices.insert(indices.end(), {base, static_cast<unsigned short>(base + 1), static_cast<unsigned short>(base + 2),
                                           base, static_cast<unsigned short>(base + 2), static_cast<unsigned short>(base + 3)});
        }

        auto vertexBuffer = std::make_unique<VertexBuffer>(graphics, m_vertices, true);
        m_vertexBuffer = vertexBuffer.get();
        AddBind(std::move(vertexBuffer));
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

        auto vertexShader = std::make_unique<VertexShader>(graphics, L"/Shaders/RainVertexShader.cso");
        auto bytecode = vertexShader->GetBytecode();
        AddBind(std::move(vertexShader));
        AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/RainPixelShader.cso"));

        const std::vector<D3D11_INPUT_ELEMENT_DESC> layout = {
            {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Color", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Texcoord", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Softness", 0, DXGI_FORMAT_R32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };
        AddBind(std::make_unique<InputLayout>(graphics, layout, bytecode.Get()));
        AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
        AddBind(std::make_unique<RasterizerState>(graphics, D3D11_CULL_NONE));
        AddBind(std::make_unique<TransformCbuf>(graphics, *this));

    }

    void Rain::Update(const DirectX::XMFLOAT3& cameraPosition, float deltaTime) noexcept
    {
        constexpr float recycleBehind = -16.0f;
        constexpr float recycleAhead = 42.0f;
        constexpr float recycleSide = 28.0f;
        constexpr float recycleBelow = -4.0f;
        constexpr float recycleAbove = 34.0f;

        const float frameTime = std::clamp(deltaTime, 0.0f, 0.1f);
        const DirectX::XMMATRIX inverseView = DirectX::XMMatrixInverse(nullptr, m_graphics.GetView());
        const DirectX::XMVECTOR cameraRight = DirectX::XMVector3Normalize(
            DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), inverseView));
        DirectX::XMVECTOR spawnDirection = DirectX::XMVector3Normalize(
            DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), inverseView));
        if (m_hasLastCameraPosition && frameTime > 0.001f)
        {
            const DirectX::XMVECTOR movement = DirectX::XMVectorSubtract(
                DirectX::XMLoadFloat3(&cameraPosition), DirectX::XMLoadFloat3(&m_lastCameraPosition));
            const float movementSpeedSquared = DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(movement)) /
                                               (frameTime * frameTime);
            if (movementSpeedSquared > 2.25f)
                spawnDirection = DirectX::XMVector3Normalize(movement);
        }

        if (!m_initialized)
        {
            for (auto& drop : m_drops)
                SpawnDrop(drop, cameraPosition, spawnDirection, cameraRight);
            m_initialized = true;
        }

        m_lastCameraPosition = cameraPosition;
        m_hasLastCameraPosition = true;
        for (std::size_t index = 0; index < m_drops.size(); ++index)
        {
            auto& drop = m_drops[index];
            drop.y -= drop.fallSpeed * frameTime;
            DirectX::XMFLOAT3 relativePosition = {
                drop.x - cameraPosition.x,
                drop.y - cameraPosition.y,
                drop.z - cameraPosition.z
            };
            const DirectX::XMVECTOR relative = DirectX::XMLoadFloat3(&relativePosition);
            const float forwardDistance = DirectX::XMVectorGetX(DirectX::XMVector3Dot(relative, spawnDirection));
            const float sideDistance = DirectX::XMVectorGetX(DirectX::XMVector3Dot(relative, cameraRight));
            if (forwardDistance < recycleBehind || forwardDistance > recycleAhead ||
                std::abs(sideDistance) > recycleSide || relativePosition.y < recycleBelow ||
                relativePosition.y > recycleAbove)
            {
                SpawnDrop(drop, cameraPosition, spawnDirection, cameraRight);
            }

            const DirectX::XMVECTOR center = DirectX::XMVectorSet(drop.x, drop.y, drop.z, 1.0f);
            const DirectX::XMVECTOR viewPosition = DirectX::XMVector3TransformCoord(center, m_graphics.GetView());
            const float distance = (std::max)(DirectX::XMVectorGetZ(viewPosition), 0.5f);
            const float perspectiveScale = std::clamp(8.0f / (std::max)(distance, 1.0f), 0.12f, 1.5f);
            const float streakWidth = drop.width * perspectiveScale;
            const float streakLength = drop.length * perspectiveScale;
            const float softness = std::clamp((12.0f - distance) / 10.0f, 0.0f, 1.0f);
            const float alpha = drop.opacity * (1.0f - softness * 0.45f);
            const DirectX::XMVECTOR halfWidth = DirectX::XMVectorScale(cameraRight, streakWidth * 0.5f);
            const DirectX::XMVECTOR halfLength = DirectX::XMVectorSet(0.0f, streakLength * 0.5f, 0.0f, 0.0f);
            DirectX::XMFLOAT3 corners[4];
            DirectX::XMStoreFloat3(&corners[0], DirectX::XMVectorAdd(DirectX::XMVectorSubtract(center, halfWidth), halfLength));
            DirectX::XMStoreFloat3(&corners[1], DirectX::XMVectorAdd(DirectX::XMVectorAdd(center, halfWidth), halfLength));
            DirectX::XMStoreFloat3(&corners[2], DirectX::XMVectorSubtract(DirectX::XMVectorAdd(center, halfWidth), halfLength));
            DirectX::XMStoreFloat3(&corners[3], DirectX::XMVectorSubtract(DirectX::XMVectorSubtract(center, halfWidth), halfLength));

            const std::size_t base = index * 4;
            const DirectX::XMFLOAT2 texcoords[4] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
            for (std::size_t corner = 0; corner < 4; ++corner)
            {
                m_vertices[base + corner] = {
                    corners[corner], {0.72f, 0.84f, 0.96f, alpha}, texcoords[corner], softness};
            }
        }
        m_vertexBuffer->Update(m_graphics, m_vertices);
    }

    void Rain::SpawnDrop(Drop& drop, const DirectX::XMFLOAT3& cameraPosition,
                         DirectX::FXMVECTOR direction, DirectX::FXMVECTOR right) noexcept
    {
        std::uniform_real_distribution<float> forwardDistance(8.0f, 38.0f);
        std::uniform_real_distribution<float> sideDistance(-24.0f, 24.0f);
        std::uniform_real_distribution<float> height(5.0f, 32.0f);

        DirectX::XMVECTOR position = DirectX::XMLoadFloat3(&cameraPosition);
        position = DirectX::XMVectorAdd(position, DirectX::XMVectorScale(direction, forwardDistance(m_randomEngine)));
        position = DirectX::XMVectorAdd(position, DirectX::XMVectorScale(right, sideDistance(m_randomEngine)));
        position = DirectX::XMVectorAdd(position, DirectX::XMVectorSet(0.0f, height(m_randomEngine), 0.0f, 0.0f));
        drop.x = DirectX::XMVectorGetX(position);
        drop.y = DirectX::XMVectorGetY(position);
        drop.z = DirectX::XMVectorGetZ(position);
    }

    VOID Rain::Draw(Graphics& graphics) const noexcept
    {
        graphics.SetAlphaBlendingEnabled(true);
        graphics.SetDepthWriteEnabled(false);
        IDrawable::Draw(graphics);
        graphics.SetDepthWriteEnabled(true);
        graphics.SetAlphaBlendingEnabled(false);
    }

    DirectX::XMMATRIX Rain::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixIdentity();
    }
}