#include "Graphics.h"

// STRG + K + 0  für collapsing all functions
namespace GGengine
{

    // Graphics Object Constructor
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

        hresult = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            D3D11_CREATE_DEVICE_DEBUG,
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
            m_sampleCount = requestedSampleCount;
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
            colorDesc.SampleDesc.Count = m_sampleCount;
            colorDesc.SampleDesc.Quality = m_sampleQuality;
            colorDesc.Usage = D3D11_USAGE_DEFAULT;
            colorDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
            hr = m_pDevice->CreateTexture2D(&colorDesc, nullptr, &m_pMultisampledColor);
            CHECK_HRESULT(hr, L"Failed to create multisampled color buffer");
            hr = m_pDevice->CreateRenderTargetView(
                m_pMultisampledColor.Get(), nullptr, &m_pMultisampledTarget);
            CHECK_HRESULT(hr, L"Failed to create multisampled render target view");
        }

        // create depth stencil
        D3D11_DEPTH_STENCIL_DESC dsDesc = {};
        dsDesc.DepthEnable = TRUE;
        dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        dsDesc.DepthFunc = D3D11_COMPARISON_LESS;
        Microsoft::WRL::ComPtr<ID3D11DepthStencilState> pDSState;
        hr = m_pDevice->CreateDepthStencilState(&dsDesc, &pDSState);
        CHECK_HRESULT(hr, L"Failed to create depth stencil state");
        m_pContext->OMSetDepthStencilState(pDSState.Get(), 1u);

        // create depth stencil texture
        Microsoft::WRL::ComPtr<ID3D11Texture2D> pDepthStencil;
        D3D11_TEXTURE2D_DESC descDepth = {};
        descDepth.Width = static_cast<UINT>(width);
        descDepth.Height = static_cast<UINT>(height);
        descDepth.MipLevels = 1u;
        descDepth.ArraySize = 1u;
        descDepth.Format = DXGI_FORMAT_D32_FLOAT;
        descDepth.SampleDesc.Count = m_sampleCount;
        descDepth.SampleDesc.Quality = m_sampleQuality;
        descDepth.Usage = D3D11_USAGE_DEFAULT;
        descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        hr = m_pDevice->CreateTexture2D(&descDepth, nullptr, &pDepthStencil);
        CHECK_HRESULT(hr, L"Failed to create depth stencil texture");

        // Create view of depth sensil texture
        D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
        descDSV.Format = DXGI_FORMAT_D32_FLOAT;
        if (m_sampleCount > 1u)
            descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
        else
        {
            descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
            descDSV.Texture2D.MipSlice = 0u;
        }
        hr = m_pDevice->CreateDepthStencilView(pDepthStencil.Get(), &descDSV, &m_pDepthStencilView);
        CHECK_HRESULT(hr, L"Failed to create depth stencil view");
        // bind depth sensil view to OM
        ID3D11RenderTargetView* renderTarget = m_sampleCount > 1u
            ? m_pMultisampledTarget.Get()
            : m_pTarget.Get();
        m_pContext->OMSetRenderTargets(1u, &renderTarget, m_pDepthStencilView.Get());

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

    // Destructor
    Graphics::~Graphics() = default;

    void Graphics::EndFrame()
    {
        if (m_sampleCount > 1u)
        {
            m_pContext->ResolveSubresource(
                m_pBackBuffer.Get(), 0u, m_pMultisampledColor.Get(), 0u,
                DXGI_FORMAT_B8G8R8A8_UNORM);
        }
        HRESULT hresult = m_pSwap->Present(1u, 0u);
        CHECK_HRESULT(hresult, L"Failed to present frame");
    }

    VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
    {
        const float color[] = {red, green, blue, 1.0f};
        ID3D11RenderTargetView* renderTarget = m_sampleCount > 1u
            ? m_pMultisampledTarget.Get()
            : m_pTarget.Get();
        m_pContext->ClearRenderTargetView(renderTarget, color);
        m_pContext->ClearDepthStencilView(m_pDepthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0u);
    }


    VOID Graphics::SetProjection(DirectX::FXMMATRIX projection) noexcept
    {
        m_projection = projection;
    }

    DirectX::XMMATRIX Graphics::GetProjection() const noexcept
    {
        return m_projection;
    }

    VOID Graphics::SetView(DirectX::FXMMATRIX view) noexcept
    {
        m_view = view;
    }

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
