#include "Graphics.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DCompiler.lib")

namespace GGengine
{

    // Graphics Object Constructor
    Graphics::Graphics(HWND hWnd)
    {
        // Local variable for Error Handling (stack memory)
        HRESULT hresult;

        m_hWnd = hWnd;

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
            0,
            nullptr,
            0,
            D3D11_SDK_VERSION,
            &sd, // pointer to a descriptor structure
            &pSwap,
            &pDevice,
            nullptr,
            &pContext);

        Microsoft::WRL::ComPtr<ID3D11Resource> pBackBuffer;
        pSwap->GetBuffer(0, __uuidof(ID3D11Resource), &pBackBuffer);
        pDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, &pTarget);
    }

    // Destructor
    Graphics::~Graphics()
    {
        if (pContext != nullptr)
        {
            pContext->Release();
        }
        if (pSwap != nullptr)
        {
            pSwap->Release();
        }
        if (pDevice != nullptr)
        {
            pDevice->Release();
        }
        if (pTarget != nullptr)
        {
            pTarget->Release();
        }
    }

    void Graphics::EndFrame()
    {
        HRESULT hresult = pSwap->Present(1u, 0u);
    }

    VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
    {
        const float color[] = {red, green, blue, 1.0f};
        pContext->ClearRenderTargetView(pTarget.Get(), color);
    }

    VOID Graphics::DrawTestTriangle(float offset1, float offset2, float offset3)
    {
        struct Vertex
        {
            float x, y;    // Position
            float r, g, b; // Added color components
        };

        const Vertex vertices[] =
            {
                {0.0f, 0.5f + offset1, 1.0f, 0.0f, 0.0f},             // top of triangle (red)
                {0.5f - offset2, -0.5f + offset2, 0.0f, 1.0f, 0.0f},  // right corner (green)
                {-0.5f - offset3, -0.5f + offset3, 0.0f, 0.0f, 1.0f}, // bottom left corner (blue)

                // Additional triangle
                /* It appears behind the first one because its being rendered after the 1st triangle vertices obviously */
                { 0.5f + offset1,  1.0f, 1.0f, 1.0f, 0.0f }, // top of second triangle (yellow)
                { 1.0f + offset2,  -0.5f, 0.0f, 1.0f, 1.0f }, // right corner of second triangle (cyan)
                { 0.5f + offset3,  -0.5f, 1.0f, 0.0f, 1.0f }, // bottom left corner of second triangle (magenta)
            };

        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        Microsoft::WRL::ComPtr<ID3DBlob> pBlob;

        HRESULT hr = D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/GGengine/Shaders/PixelShader.cso", &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, L"Failed to load PixelShader.cso", L"Error", MB_OK);
        }

        pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/GGengine/Shaders/VertexShader.cso", &pBlob);
        pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        const D3D11_INPUT_ELEMENT_DESC ied[] =
            {
                {"Position", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
                {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 8u, D3D11_INPUT_PER_VERTEX_DATA, 0} // Added color input layout
            };

        pDevice->CreateInputLayout(
            ied, (UINT)std::size(ied),
            pBlob->GetBufferPointer(),
            pBlob->GetBufferSize(),
            &pInputLayout);

        pContext->IASetInputLayout(pInputLayout.Get());
        pContext->OMSetRenderTargets(1u, pTarget.GetAddressOf(), nullptr);
        pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        RECT rect;
        GetClientRect(m_hWnd, &rect);
        float width = static_cast<float>(rect.right - rect.left);
        float height = static_cast<float>(rect.bottom - rect.top);

        D3D11_VIEWPORT viewport;
        viewport.Width = width;
        viewport.Height = height;
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;
        viewport.TopLeftX = 0;
        viewport.TopLeftY = 0;
        pContext->RSSetViewports(1u, &viewport);

        pContext->Draw((UINT)std::size(vertices), 0u);
    }

} // end namespace GGengine