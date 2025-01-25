#include "Graphics.h"

// STRG + K + 0  für collapsing all functions
namespace GGengine
{
    // Graphics Object Constructor
    Graphics::Graphics(HWND hWnd, Window *window)
    {
        RECT rect;
        GetClientRect(m_hWnd, &rect);
        float width = static_cast<float>(rect.right - rect.left);
        float height = static_cast<float>(rect.bottom - rect.top);
        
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
        m_pDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, &m_pTarget);

        // create depth stencil
        D3D11_DEPTH_STENCIL_DESC dsDesc = {};
        dsDesc.DepthEnable = TRUE;
        dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        dsDesc.DepthFunc = D3D11_COMPARISON_LESS;
        Microsoft::WRL::ComPtr<ID3D11DepthStencilState> pDSState;

        m_pDevice->CreateDepthStencilState(&dsDesc, &pDSState);
        m_pContext->OMSetDepthStencilState(pDSState.Get(), 1u);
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
    }

    VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
    {
        const float color[] = {red, green, blue, 1.0f};
        m_pContext->ClearRenderTargetView(m_pTarget.Get(), color);
    }

    std::wstring Graphics::FindExePath()
    {
        // DYNAMIC PATH TESTING
        // Get the path to the executable
        wchar_t exePath[MAX_PATH];
        GetModuleFileName(NULL, exePath, MAX_PATH);

        // Remove the executable name to get the directory
        std::wstring exeDir(exePath);
        exeDir = exeDir.substr(0, exeDir.find_last_of(L"\\"));

        return exeDir;
    }
}
