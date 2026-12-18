#pragma once

#include "IDrawable.h"
#include "VertexBuffer.h"

namespace GGengine
{
    class GGENGINE_API Rain : public IDrawable
    {
    public:
        explicit Rain(Graphics& graphics);

        void Update(const DirectX::XMFLOAT3& cameraPosition, float deltaTime) noexcept;
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        struct Vertex
        {
            DirectX::XMFLOAT3 position;
            DirectX::XMFLOAT3 color;
        };

        struct Drop
        {
            float x;
            float y;
            float z;
        };

        Graphics& m_graphics;
        VertexBuffer* m_vertexBuffer = nullptr;
        std::vector<Drop> m_drops;
        std::vector<Vertex> m_vertices;
        DirectX::XMFLOAT3 m_cameraPosition{};
    };
}