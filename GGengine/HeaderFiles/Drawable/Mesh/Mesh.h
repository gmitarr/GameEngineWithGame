#pragma once

#include "IDrawable.h"
#include <string>

namespace GGengine
{
    struct MeshLightData
    {
        DirectX::XMFLOAT4 directionAmbient;
        DirectX::XMFLOAT4 colorIntensity;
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

        void SetTransform(const DirectX::XMFLOAT3& position,
                          const DirectX::XMFLOAT3& rotation,
                          const DirectX::XMFLOAT3& scale) noexcept;

        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        DirectX::XMFLOAT3 m_position = {0.0f, 0.0f, 20.0f};
        DirectX::XMFLOAT3 m_rotation = {0.0f, 0.0f, 0.0f};
        DirectX::XMFLOAT3 m_scale = {1.0f, 1.0f, 1.0f};
    };
}
