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

        Microsoft::WRL::ComPtr<ID3D11Resource> pBackBuffer;
        m_pSwap->GetBuffer(0, __uuidof(ID3D11Resource), &pBackBuffer);
        hr = m_pDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, &m_pTarget);

        /** GET RECT SIZE viewport ***********************************************************/
        RECT rect;
        GetClientRect(m_hWnd, &rect);
        FLOAT width = static_cast<FLOAT>(rect.right - rect.left);
        FLOAT height = static_cast<FLOAT>(rect.bottom - rect.top);
        /** GET RECT SIZE viewport ***********************************************************/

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
        descDepth.Width = width;
        descDepth.Height = height;
        descDepth.MipLevels = 1u;
        descDepth.ArraySize = 1u;
        descDepth.Format = DXGI_FORMAT_D32_FLOAT;
        descDepth.SampleDesc.Count = 1u;
        descDepth.SampleDesc.Quality = 0u;
        descDepth.Usage = D3D11_USAGE_DEFAULT;
        descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        hr = m_pDevice->CreateTexture2D(&descDepth, nullptr, &pDepthStencil);
        CHECK_HRESULT(hr, L"Failed to create depth stencil texture");

        // Create view of depth sensil texture
        D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
        descDSV.Format = DXGI_FORMAT_D32_FLOAT;
        descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        descDSV.Texture2D.MipSlice = 0u;
        hr = m_pDevice->CreateDepthStencilView(pDepthStencil.Get(), &descDSV, &m_pDepthStencilView);
        CHECK_HRESULT(hr, L"Failed to create depth stencil view");
        // bind depth sensil view to OM
        m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), m_pDepthStencilView.Get());    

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
    Graphics::~Graphics()
    {
        if (m_pContext != nullptr)
        {
            m_pContext->Release();
        }
        if (m_pSwap != nullptr)
        {
            m_pSwap->Release();
        }
        if (m_pDevice != nullptr)
        {
            m_pDevice->Release();
        }
        if (m_pTarget != nullptr)
        {
            m_pTarget->Release();
        }
    }

    void Graphics::EndFrame()
    {
        HRESULT hresult = m_pSwap->Present(1u, 0u);
        CHECK_HRESULT(hresult, L"Failed to present frame");
    }

    VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
    {
        const float color[] = {red, green, blue, 1.0f};
        m_pContext->ClearRenderTargetView(m_pTarget.Get(), color);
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
