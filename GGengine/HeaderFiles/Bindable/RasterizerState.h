#pragma once

#include "IBindable.h"

namespace GGengine
{
    class GGENGINE_API RasterizerState : public IBindable
    {
    public:
        RasterizerState(Graphics& graphics, D3D11_CULL_MODE cullMode,
                D3D11_FILL_MODE fillMode = D3D11_FILL_SOLID);
        void Bind(Graphics& graphics) noexcept override;

    private:
        Microsoft::WRL::ComPtr<ID3D11RasterizerState> m_pState;
    };
}
