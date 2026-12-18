#include "Graphics.h"

// STRG + K + 0  für collapsing all functions
namespace GGengine
{

    // Graphics Object Constructor
    // Gets called once during the initialization of the Graphics object
    Graphics::Graphics(HWND hWnd, Window *window)
    {
        HRESULT hr;

        // Local variable for Error Handling (stack memory)
        HRESULT hresult;

        m_hWnd = hWnd;
        m_MainWindow = window;

        DXGI_SWAP_CHAIN_DESC sd = {};
        sd.BufferDesc.Width = 0;
        sd.BufferDesc.Height = 0;
        sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        sd.BufferDesc.RefreshRate.Numerator = 0;
        sd.BufferDesc.RefreshRate.Denominator = 0;
        sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
        sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.BufferCount = 1;
        sd.OutputWindow = hWnd;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        sd.Flags = 0;

    #ifdef _DEBUG
        constexpr UINT deviceFlags = D3D11_CREATE_DEVICE_DEBUG;
    #else
        constexpr UINT deviceFlags = 0u;
    #endif

        hresult = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            deviceFlags,
            nullptr,
            0,
            D3D11_SDK_VERSION,
            &sd, // pointer to a descriptor structure
            &m_pSwap,
            &m_pDevice,
            nullptr,
            &m_pContext);

        hresult = m_pSwap->GetBuffer(0, IID_PPV_ARGS(&m_pBackBuffer));
        CHECK_HRESULT(hresult, L"Failed to get swap-chain back buffer");
        hr = m_pDevice->CreateRenderTargetView(m_pBackBuffer.Get(), nullptr, &m_pTarget);
        CHECK_HRESULT(hr, L"Failed to create back-buffer render target view");

        /** GET RECT SIZE viewport ***********************************************************/
        RECT rect;
        GetClientRect(m_hWnd, &rect);
        FLOAT width = static_cast<FLOAT>(rect.right - rect.left);
        FLOAT height = static_cast<FLOAT>(rect.bottom - rect.top);
        /** GET RECT SIZE viewport ***********************************************************/

        constexpr UINT requestedSampleCount = 4u;
        UINT colorQualityLevels = 0u;
        UINT depthQualityLevels = 0u;
        const HRESULT colorSupport = m_pDevice->CheckMultisampleQualityLevels(
            DXGI_FORMAT_B8G8R8A8_UNORM, requestedSampleCount, &colorQualityLevels);
        const HRESULT depthSupport = m_pDevice->CheckMultisampleQualityLevels(
            DXGI_FORMAT_D32_FLOAT, requestedSampleCount, &depthQualityLevels);
        if (SUCCEEDED(colorSupport) && SUCCEEDED(depthSupport) &&
            colorQualityLevels > 0u && depthQualityLevels > 0u)
        {
            const UINT supportedQualityLevels = colorQualityLevels < depthQualityLevels
                ? colorQualityLevels
                : depthQualityLevels;
            m_sampleQuality = supportedQualityLevels - 1u;

            D3D11_TEXTURE2D_DESC colorDesc = {};
            colorDesc.Width = static_cast<UINT>(width);
            colorDesc.Height = static_cast<UINT>(height);
            colorDesc.MipLevels = 1u;
            colorDesc.ArraySize = 1u;
            colorDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            colorDesc.SampleDesc.Count = requestedSampleCount;
            colorDesc.SampleDesc.Quality = m_sampleQuality;
            colorDesc.Usage = D3D11_USAGE_DEFAULT;
            colorDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
            hr = m_pDevice->CreateTexture2D(&colorDesc, nullptr, &m_pMultisampledColor);
            if (SUCCEEDED(hr))
            {
                hr = m_pDevice->CreateRenderTargetView(
                    m_pMultisampledColor.Get(), nullptr, &m_pMultisampledTarget);
            }
            if (FAILED(hr))
            {
                CHECK_HRESULT(hr, L"Failed to create multisampled color target");
                m_pMultisampledColor.Reset();
                m_pMultisampledTarget.Reset();
                m_sampleQuality = 0u;
            }
            else
            {
                m_sampleCount = requestedSampleCount;
            }
        }

        D3D11_DEPTH_STENCIL_DESC dsDesc = {};
        dsDesc.DepthEnable = TRUE;
        dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        dsDesc.DepthFunc = D3D11_COMPARISON_LESS;
        hr = m_pDevice->CreateDepthStencilState(&dsDesc, &m_pDepthStencilState);
        CHECK_HRESULT(hr, L"Failed to create depth stencil state");
        D3D11_DEPTH_STENCIL_DESC depthReadDesc = dsDesc;
        depthReadDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
        hr = m_pDevice->CreateDepthStencilState(&depthReadDesc, &m_pDepthReadState);
        CHECK_HRESULT(hr, L"Failed to create depth-read stencil state");
        m_pContext->OMSetDepthStencilState(m_pDepthStencilState.Get(), 1u);

        D3D11_BLEND_DESC blendDesc = {};
        auto& renderTargetBlend = blendDesc.RenderTarget[0];
        renderTargetBlend.BlendEnable = TRUE;
        renderTargetBlend.SrcBlend = D3D11_BLEND_SRC_ALPHA;
        renderTargetBlend.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        renderTargetBlend.BlendOp = D3D11_BLEND_OP_ADD;
        renderTargetBlend.SrcBlendAlpha = D3D11_BLEND_ONE;
        renderTargetBlend.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        renderTargetBlend.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        renderTargetBlend.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        hr = m_pDevice->CreateBlendState(&blendDesc, &m_pAlphaBlendState);
        CHECK_HRESULT(hr, L"Failed to create alpha blend state");

        D3D11_TEXTURE2D_DESC descDepth = {};
        descDepth.Width = static_cast<UINT>(width);
        descDepth.Height = static_cast<UINT>(height);
        descDepth.MipLevels = 1u;
        descDepth.ArraySize = 1u;
        descDepth.Format = DXGI_FORMAT_D32_FLOAT;
        descDepth.SampleDesc.Count = 1u;
        descDepth.Usage = D3D11_USAGE_DEFAULT;
        descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;

        Microsoft::WRL::ComPtr<ID3D11Texture2D> pDepthStencil;
        hr = m_pDevice->CreateTexture2D(&descDepth, nullptr, &pDepthStencil);
        CHECK_HRESULT(hr, L"Failed to create depth stencil texture");

        D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
        descDSV.Format = DXGI_FORMAT_D32_FLOAT;
        descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        descDSV.Texture2D.MipSlice = 0u;
        hr = m_pDevice->CreateDepthStencilView(pDepthStencil.Get(), &descDSV, &m_pDepthStencilView);
        CHECK_HRESULT(hr, L"Failed to create depth stencil view");

        if (m_sampleCount > 1u)
        {
            Microsoft::WRL::ComPtr<ID3D11Texture2D> pMultisampledDepth;
            descDepth.SampleDesc.Count = m_sampleCount;
            descDepth.SampleDesc.Quality = m_sampleQuality;
            hr = m_pDevice->CreateTexture2D(&descDepth, nullptr, &pMultisampledDepth);

            if (SUCCEEDED(hr))
            {
                D3D11_DEPTH_STENCIL_VIEW_DESC multisampledDSV = {};
                multisampledDSV.Format = DXGI_FORMAT_D32_FLOAT;
                multisampledDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
                hr = m_pDevice->CreateDepthStencilView(
                    pMultisampledDepth.Get(), &multisampledDSV, &m_pMultisampledDepthStencilView);
            }

            if (FAILED(hr))
            {
                CHECK_HRESULT(hr, L"Failed to create multisampled depth target");
                m_pMultisampledColor.Reset();
                m_pMultisampledTarget.Reset();
                m_pMultisampledDepthStencilView.Reset();
                m_sampleCount = 1u;
                m_sampleQuality = 0u;
            }
        }

        m_antiAliasingEnabled = m_sampleCount > 1u;
        ID3D11RenderTargetView* renderTarget = m_antiAliasingEnabled
            ? m_pMultisampledTarget.Get()
            : m_pTarget.Get();
        ID3D11DepthStencilView* depthTarget = m_antiAliasingEnabled
            ? m_pMultisampledDepthStencilView.Get()
            : m_pDepthStencilView.Get();
        m_pContext->OMSetRenderTargets(1u, &renderTarget, depthTarget);

        /** Setting viewport ***********************************************************/

        D3D11_VIEWPORT viewport;
        viewport.Width = width;
        viewport.Height = height;
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;
        viewport.TopLeftX = 0;
        viewport.TopLeftY = 0;
        m_pContext->RSSetViewports(1u, &viewport);
    }
/****************************************************************************************** */
    // Destructor
    Graphics::~Graphics() = default;

/****************************************************************************************** */

    void Graphics::EndFrame()
    {
        if (m_antiAliasingEnabled)
        {
            m_pContext->ResolveSubresource(
                m_pBackBuffer.Get(), 0u, m_pMultisampledColor.Get(), 0u,
                DXGI_FORMAT_B8G8R8A8_UNORM);
        }
        HRESULT hresult = m_pSwap->Present(m_vSyncEnabled ? 1u : 0u, 0u);
        CHECK_HRESULT(hresult, L"Failed to present frame");
    }
/****************************************************************************************** */

    VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
    {
        const float color[] = {red, green, blue, 1.0f};
        ID3D11RenderTargetView* renderTarget = m_antiAliasingEnabled
            ? m_pMultisampledTarget.Get()
            : m_pTarget.Get();
        m_pContext->ClearRenderTargetView(renderTarget, color);
        ID3D11DepthStencilView* depthTarget = m_antiAliasingEnabled
            ? m_pMultisampledDepthStencilView.Get()
            : m_pDepthStencilView.Get();
        m_pContext->ClearDepthStencilView(depthTarget, D3D11_CLEAR_DEPTH, 1.0f, 0u);
    }

    void Graphics::SetAlphaBlendingEnabled(bool enabled) noexcept
    {
        const FLOAT blendFactor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        m_pContext->OMSetBlendState(enabled ? m_pAlphaBlendState.Get() : nullptr, blendFactor, 0xffffffffu);
    }

    void Graphics::SetDepthWriteEnabled(bool enabled) noexcept
    {
        m_pContext->OMSetDepthStencilState(
            enabled ? m_pDepthStencilState.Get() : m_pDepthReadState.Get(), 1u);
    }
/****************************************************************************************** */

    void Graphics::SetVSyncEnabled(bool enabled) noexcept
    {
        m_vSyncEnabled = enabled;
    }

    bool Graphics::IsVSyncEnabled() const noexcept
    {
        return m_vSyncEnabled;
    }

    bool Graphics::SetAntiAliasingEnabled(bool enabled) noexcept
    {
        if (enabled && m_sampleCount == 1u)
            return false;

        if (m_antiAliasingEnabled == enabled)
            return true;

        m_antiAliasingEnabled = enabled;
        ID3D11RenderTargetView* renderTarget = enabled
            ? m_pMultisampledTarget.Get()
            : m_pTarget.Get();
        ID3D11DepthStencilView* depthTarget = enabled
            ? m_pMultisampledDepthStencilView.Get()
            : m_pDepthStencilView.Get();
        m_pContext->OMSetRenderTargets(1u, &renderTarget, depthTarget);
        return true;
    }
/****************************************************************************************** */

    bool Graphics::IsAntiAliasingEnabled() const noexcept
    {
        return m_antiAliasingEnabled;
    }
/****************************************************************************************** */

    bool Graphics::IsAntiAliasingSupported() const noexcept
    {
        return m_sampleCount > 1u;
    }
/****************************************************************************************** */


    VOID Graphics::SetProjection(DirectX::FXMMATRIX projection) noexcept
    {
        m_projection = projection;
    }
/****************************************************************************************** */

    DirectX::XMMATRIX Graphics::GetProjection() const noexcept
    {
        return m_projection;
    }
/****************************************************************************************** */

    VOID Graphics::SetView(DirectX::FXMMATRIX view) noexcept
    {
        m_view = view;
    }
/****************************************************************************************** */

    DirectX::XMMATRIX Graphics::GetView() const noexcept
    {
        return m_view;
    }


    // std::wstring Graphics::FindExePath()
    // {
    //     // DYNAMIC PATH TESTING
    //     // Get the path to the executable
    //     wchar_t exePath[MAX_PATH];
    //     GetModuleFileName(NULL, exePath, MAX_PATH);

    //     // Remove the executable name to get the directory
    //     std::wstring exeDir(exePath);
    //     exeDir = exeDir.substr(0, exeDir.find_last_of(L"\\"));

    //     return exeDir;
    // }

} // namespace GGengine
