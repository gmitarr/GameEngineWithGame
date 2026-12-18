#pragma once

#include "IDrawable.h"
#include "VertexBuffer.h"
#include <random>

namespace GGengine
{
    class GGENGINE_API Rain : public IDrawable
    {
    public:
        explicit Rain(Graphics& graphics);

        void Update(const DirectX::XMFLOAT3& cameraPosition, float deltaTime) noexcept;
        VOID Draw(Graphics& graphics) const noexcept override;
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        struct Vertex
        {
            DirectX::XMFLOAT3 position;
            DirectX::XMFLOAT4 color;
            DirectX::XMFLOAT2 texcoord;
            float softness;
        };

        struct Drop
        {
            float x;
            float y;
            float z;
            float fallSpeed;
            float width;
            float length;
            float opacity;
        };

        void SpawnDrop(Drop& drop, const DirectX::XMFLOAT3& cameraPosition,
                       DirectX::FXMVECTOR direction, DirectX::FXMVECTOR right) noexcept;

        Graphics& m_graphics;
        VertexBuffer* m_vertexBuffer = nullptr;
        std::vector<Drop> m_drops;
        std::vector<Vertex> m_vertices;
        DirectX::XMFLOAT3 m_lastCameraPosition{};
        bool m_hasLastCameraPosition = false;
        bool m_initialized = false;
        std::mt19937 m_randomEngine;
    };
}