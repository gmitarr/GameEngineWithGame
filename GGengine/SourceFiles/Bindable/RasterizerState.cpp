#include "RasterizerState.h"

namespace GGengine
{
    RasterizerState::RasterizerState(Graphics& graphics, D3D11_CULL_MODE cullMode)
    {
        D3D11_RASTERIZER_DESC desc = {};
        desc.FillMode = D3D11_FILL_SOLID;
        desc.CullMode = cullMode;
        desc.FrontCounterClockwise = FALSE;
        desc.DepthClipEnable = TRUE;

        GetDevice(graphics)->CreateRasterizerState(&desc, &m_pState);
    }

    void RasterizerState::Bind(Graphics& graphics) noexcept
    {
        GetContext(graphics)->RSSetState(m_pState.Get());
    }
}
