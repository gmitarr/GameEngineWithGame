#pragma once

#include "IBindable.h"
#include <string>

struct IWICBitmapSource;

namespace GGengine
{
    class GGENGINE_API Texture : public IBindable
    {
    public:
        Texture(Graphics& graphics, const std::wstring& path);
        void Bind(Graphics& graphics) noexcept override;

    private:
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_pTextureView;
        Microsoft::WRL::ComPtr<ID3D11SamplerState> m_pSampler;
    };
}
