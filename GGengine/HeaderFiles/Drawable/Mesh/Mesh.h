#pragma once

#include "IDrawable.h"
#include "Texture.h"
#include "PixelShader.h"
#include "RasterizerState.h"
#include <string>
#include <vector>

namespace GGengine
{
    struct MeshLightData
    {
        DirectX::XMFLOAT4 directionAmbient;
        DirectX::XMFLOAT4 colorIntensity;
    };

    struct MeshBounds
    {
        DirectX::XMFLOAT3 center;
        DirectX::XMFLOAT3 halfSize;
    };

    class GGENGINE_API Mesh : public IDrawable
    {
    public:
        Mesh(Graphics& graphics, const std::wstring& path);
        Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath);
        Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
             D3D11_CULL_MODE cullMode);
           Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
               const MeshLightData& light);
           Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
               D3D11_CULL_MODE cullMode, const MeshLightData& light);

        VOID Draw(Graphics& graphics) const noexcept override;
        void DrawWireframe(Graphics& graphics) const noexcept;

        void SetTransform(const DirectX::XMFLOAT3& position,
                          const DirectX::XMFLOAT3& rotation,
                          const DirectX::XMFLOAT3& scale) noexcept;

        DirectX::XMMATRIX GetTransformXM() const noexcept override;
        const MeshBounds& GetLocalBounds() const noexcept { return m_localBounds; }

    private:
        struct MaterialBatch
        {
            std::unique_ptr<IndexBuffer> indexBuffer;
            std::unique_ptr<Texture> texture;
            UINT indexCount = 0u;
        };

        std::vector<MaterialBatch> m_materialBatches;
        std::unique_ptr<PixelShader> m_wireframePixelShader;
        std::unique_ptr<RasterizerState> m_wireframeRasterizerState;
        MeshBounds m_localBounds{};
        DirectX::XMFLOAT3 m_position = {0.0f, 0.0f, 20.0f};
        DirectX::XMFLOAT3 m_rotation = {0.0f, 0.0f, 0.0f};
        DirectX::XMFLOAT3 m_scale = {1.0f, 1.0f, 1.0f};
    };
}
