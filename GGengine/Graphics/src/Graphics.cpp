#include "Graphics.h"
#include "Window.h" // Include the Window header file

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DCompiler.lib")

// Define this macro to suppress rotation
#define SUPPRESS_ROTATION 0

// STRG + K + 0  für collapsing all functions
namespace GGengine
{
    // Graphics Object Constructor
    Graphics::Graphics(HWND hWnd, Window *window)
    {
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

    /** Currently is drawing a hexagon */
    VOID Graphics::DrawTestTriangle(float offset1, float offset2, float offset3)
    {
        struct Vertex
        {
            float x, y;    // Position
            float r, g, b; // Added color components
        };
        Vertex vertices[] =
            {
                {0.0f, 0.5f + offset1, 1.0f, 0.0f, 0.0f},
                {0.5f, -0.5f, 0.0f, 1.0f, 0.0f},
                {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f},
            };
        // Empty Vertex Buffer COM object
        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // Buffer Descriptor
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        /* Creating the Vertex Buffer with this function by passing:
         * the vertex buffer COM object
         * the buffer descriptor
         * and the subresource data
         */
        m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        /* Pixel Shader */
        // Empty Pixel Shader COM object
        Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        // Blob for Pixel Shader
        // Blob (Binary Large Object) is a data structure that holds compiled shader code
        Microsoft::WRL::ComPtr<ID3DBlob> pBlob;
        // Compile the Pixel Shader file and check for errors
        HRESULT hr = D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/PixelShaderTriangle.cso", &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, L"Failed to load PixelShader.cso", L"Error", MB_OK);
        }
        // Create the Pixel Shader
        m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        /* Vertex Shader */
        // Empty Vertex Shader COM object
        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/VertexShaderTriangle.cso", &pBlob);
        // Create the Vertex Shader
        m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        // Set the Vertex Shader to the Input Assembler stage of the pipeline
        // the GPU can access it during the draw call
        m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        // Input Layout
        // The InputLayout in Direct3D 11 defines how the vertex data is interpreted by the input-assembler stage of the graphics pipeline.
        // It specifies the format of the vertex data, including the types and order of the elements in each vertex, such as position, color, texture coordinates, normals, etc.
        /* Purpose of InputLayout */
        /* The InputLayout is used to describe the structure of the vertex data so that the GPU knows how to read and interpret the data correctly. It ensures that the vertex data in the vertex buffer matches the input expected by the vertex shader.
         */
        Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        const D3D11_INPUT_ELEMENT_DESC ied[] =
            {
                {"Position", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
                {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 8u, D3D11_INPUT_PER_VERTEX_DATA, 0} // Added color input layout
            };

        m_pDevice->CreateInputLayout(
            ied, (UINT)std::size(ied),
            pBlob->GetBufferPointer(),
            pBlob->GetBufferSize(),
            &pInputLayout);

        m_pContext->IASetInputLayout(pInputLayout.Get());
        m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), nullptr);
        m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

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
        m_pContext->RSSetViewports(1u, &viewport);

        m_pContext->Draw((UINT)std::size(vertices), 0u);
    }

    VOID Graphics::DrawTestHexagonWithoutIndices(float wobble)
    {
        struct Vertex
        {
            float x, y;    // Position
            float r, g, b; // Added color components
        };
        Vertex vertices[] =
            {
                {0.0f, 0.5f + wobble, 1.0f, 0.0f, 0.0f},
                {0.5f, -0.5f, 0.0f, 1.0f, 0.0f},
                {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f},

                {0.0f, 0.5f + wobble, 1.0f, 0.0f, 0.0f},
                {-0.5f, -0.5f, 0.0f, 1.0f, 0.0f},
                {-0.3f, 0.3f, 0.0f, 1.0f, 0.0f},

                {0.0f, 0.5f + wobble, 1.0f, 0.0f, 0.0f},
                {0.3f, 0.3f, 0.0f, 1.0f, 0.0f},
                {0.5f, -0.5f, 0.0f, 1.0f, 0.0f},

                {0.0f, -0.8f, 1.0f, 0.0f, 0.0f},
                {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f},
                {0.5f, -0.5f, 0.0f, 1.0f, 0.0f},
            };
        // Empty Vertex Buffer COM object
        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // Buffer Descriptor
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        /* Creating the Vertex Buffer with this function by passing:
         * the vertex buffer COM object
         * the buffer descriptor
         * and the subresource data
         */
        m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        /* Pixel Shader */
        // Empty Pixel Shader COM object
        Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        // Blob for Pixel Shader
        // Blob (Binary Large Object) is a data structure that holds compiled shader code
        Microsoft::WRL::ComPtr<ID3DBlob> pBlob;
        // Compile the Pixel Shader file and check for errors
        HRESULT hr = D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/PixelShaderTriangle.cso", &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, L"Failed to load PixelShader.cso", L"Error", MB_OK);
        }
        // Create the Pixel Shader
        m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        /* Vertex Shader */
        // Empty Vertex Shader COM object
        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/VertexShaderTriangle.cso", &pBlob);
        // Create the Vertex Shader
        m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        // Set the Vertex Shader to the Input Assembler stage of the pipeline
        // the GPU can access it during the draw call
        m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        // Input Layout
        // The InputLayout in Direct3D 11 defines how the vertex data is interpreted by the input-assembler stage of the graphics pipeline.
        // It specifies the format of the vertex data, including the types and order of the elements in each vertex, such as position, color, texture coordinates, normals, etc.
        /* Purpose of InputLayout */
        /* The InputLayout is used to describe the structure of the vertex data so that the GPU knows how to read and interpret the data correctly. It ensures that the vertex data in the vertex buffer matches the input expected by the vertex shader.
         */
        Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        const D3D11_INPUT_ELEMENT_DESC ied[] =
            {
                {"Position", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
                {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 8u, D3D11_INPUT_PER_VERTEX_DATA, 0} // Added color input layout
            };

        m_pDevice->CreateInputLayout(
            ied, (UINT)std::size(ied),
            pBlob->GetBufferPointer(),
            pBlob->GetBufferSize(),
            &pInputLayout);

        m_pContext->IASetInputLayout(pInputLayout.Get());
        m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), nullptr);
        m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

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
        m_pContext->RSSetViewports(1u, &viewport);

        m_pContext->Draw((UINT)std::size(vertices), 0u);
    }

    VOID Graphics::DrawTestHexagonWithIndices(float angle, LPPOINT MousePosition) // DrawTestHexagon function definition
    {
        struct Vertex
        {
            struct
            {
                float x, y; // Position
            } pos;
            struct
            {
                float r, g, b; // Added color components
            } color;
        };
        // Setting viewport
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
        m_pContext->RSSetViewports(1u, &viewport);

        float normX = (static_cast<float>(MousePosition->x) / width) * 2 - 1;
        float normY = (-static_cast<float>(MousePosition->y) / height) * 2 + 1;

        // const Vertex vertices[] =
        //     {
        //         {0.0f, 0.5f, 1.0f, 0.0f, 0.0f},   // top of hexagon (red)
        //         {0.3f, 0.25f, 0.0f, 0.0f, 0.0f},  // top right of hexagon (green)
        //         {0.5f, -0.5f, 0.0f, 1.0f, 0.0f},  // bottom right of hexagon (blue)
        //         {0.0f, -0.8f, 1.0f, 1.0f, 1.0f},  // bottom of hexagon (yellow)
        //         {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f}, // bottom left of hexagon (cyan)
        //         {-0.3f, 0.25f, 1.0f, 0.0f, 1.0f}, // top left of hexagon (magenta)
        //     };

        const Vertex vertices[] =
            {
                {normX + 0.0f, normY + 0.5f + angle, 1.0f, 0.0f, 0.0f}, // top of hexagon (red)
                {normX + 0.3f, normY + 0.25f, 0.0f, 0.0f, 0.0f},        // top right of hexagon (green)
                {normX + 0.5f, normY + -0.5f, 0.0f, 1.0f, 0.0f},        // bottom right of hexagon (blue)
                {normX + 0.0f, normY + -0.8f, 1.0f, 1.0f, 1.0f},        // bottom of hexagon (yellow)
                {normX + -0.5f, normY + -0.5f, 0.0f, 0.0f, 1.0f},       // bottom left of hexagon (cyan)
                {normX + -0.3f, normY + 0.25f, 1.0f, 0.0f, 1.0f},       // top left of hexagon (magenta)
            };

        // Empty Vertex Buffer COM object
        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // Buffer Descriptor
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        /* Creating the Vertex Buffer with this function by passing:
         * the vertex buffer COM object
         * the buffer descriptor
         * and the subresource data
         */
        m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        // Indices for the hexagon vertices in the vertex buffer
        const unsigned short indices[] =
            {
                0,
                1,
                2,
                2,
                3,
                4,
                0,
                2,
                4,
                0,
                4,
                5,
            };

        Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
        D3D11_BUFFER_DESC ibd = {};
        ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibd.Usage = D3D11_USAGE_DEFAULT;
        ibd.CPUAccessFlags = 0u;
        ibd.MiscFlags = 0u;
        ibd.ByteWidth = sizeof(indices);
        ibd.StructureByteStride = sizeof(unsigned short);
        D3D11_SUBRESOURCE_DATA isd = {};
        isd.pSysMem = indices;
        m_pDevice->CreateBuffer(&ibd, &isd, &pIndexBuffer);

        m_pContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0u);

        // CreateConstantBuffer(angle);
        CreateConstantBufferWithDirectXMath(angle);

        /* Pixel Shader */
        // Empty Pixel Shader COM object
        Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        // Blob for Pixel Shader
        // Blob (Binary Large Object) is a data structure that holds compiled shader code
        Microsoft::WRL::ComPtr<ID3DBlob> pBlob;
        // Compile the Pixel Shader file and check for errors
        HRESULT hr = D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/PixelShaderTriangle.cso", &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, L"Failed to load PixelShader.cso", L"Error", MB_OK);
        }
        // Create the Pixel Shader
        m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        /* Vertex Shader */
        // Empty Vertex Shader COM object
        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/VertexShaderTriangle.cso", &pBlob);
        // Create the Vertex Shader
        m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        // Set the Vertex Shader to the Input Assembler stage of the pipeline
        // the GPU can access it during the draw call
        m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        // Input Layout
        // The InputLayout in Direct3D 11 defines how the vertex data is interpreted by the input-assembler stage of the graphics pipeline.
        // It specifies the format of the vertex data, including the types and order of the elements in each vertex, such as position, color, texture coordinates, normals, etc.
        /* Purpose of InputLayout */
        /* The InputLayout is used to describe the structure of the vertex data so that the GPU knows how to read and interpret the data correctly. It ensures that the vertex data in the vertex buffer matches the input expected by the vertex shader.
         */
        Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        const D3D11_INPUT_ELEMENT_DESC ied[] =
            {
                {"Position", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
                {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 8u, D3D11_INPUT_PER_VERTEX_DATA, 0} // Added color input layout
            };

        m_pDevice->CreateInputLayout(
            ied, (UINT)std::size(ied),
            pBlob->GetBufferPointer(),
            pBlob->GetBufferSize(),
            &pInputLayout);

        m_pContext->IASetInputLayout(pInputLayout.Get());
        m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), nullptr);
        m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        m_pContext->DrawIndexed((UINT)std::size(indices), 0u, 0u);
    }

    VOID Graphics::CreateConstantBuffer(float angle)
    {
        // Create constant buffer for transformation matrix
        struct ConstantBuffer
        {
            struct
            {
                float element[4][4];
            } transformation;
        };

        const ConstantBuffer cb =
            {
                {(3.0f / 4.0f) * std::cos(angle), std::sin(angle), 0.0f, 0.0f,
                 -(3.0f / 4.0f) * std::sin(angle), std::cos(angle), 0.0f, 0.0f,
                 0.0f, 0.0f, 1.0f, 0.0f,
                 0.0f, 0.0f, 0.0f, 1.0f}};

        // Constant Buffer
        Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
        D3D11_BUFFER_DESC cbd = {};
        cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbd.Usage = D3D11_USAGE_DYNAMIC;
        cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        cbd.MiscFlags = 0u;
        cbd.ByteWidth = sizeof(cb);
        cbd.StructureByteStride = 0u;
        D3D11_SUBRESOURCE_DATA csd = {};
        csd.pSysMem = &cb;

        HRESULT hr = m_pDevice->CreateBuffer(&cbd, &csd, &pConstantBuffer);
        if (FAILED(hr))
        {
            _com_error err(hr); // Create a _com_error object from the HRESULT
            std::wstring errorMessage = L"Failed to create constant buffer:\n";
            errorMessage += err.ErrorMessage(); // Append the error message

            // Display the error message in a message box
            MessageBoxW(
                nullptr,              // Owner window handle (nullptr for no owner)
                errorMessage.c_str(), // Message text
                L"Error",             // Message box title
                MB_ICONERROR | MB_OK  // Icon and buttons
            );

            // Optionally, handle the error further (e.g., log it, throw an exception, etc.)
        }
        // Create constant buffer
        m_pContext->VSSetConstantBuffers(0u, 1u, pConstantBuffer.GetAddressOf());
    }

    VOID Graphics::CreateConstantBufferWithDirectXMath(float angle)
    {
        // Create constant buffer for transformation matrix
        struct ConstantBuffer
        {
            DirectX::XMMATRIX transform;
        };

#if SUPPRESS_ROTATION == 1
        angle = 0; // Suppress the circular rotation
#endif

        // TRANSFORMATION
        const ConstantBuffer cb =
            {
                {DirectX::XMMatrixTranspose(
                    DirectX::XMMatrixRotationX(angle) *
                    DirectX::XMMatrixRotationZ(angle)
                    // DirectX::XMMatrixScaling(3.0f / 4.0f, 1.0f, 1.0f)
                    //  DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5, 10.0f)
                    )

                }};
        // Constant Buffer
        Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
        D3D11_BUFFER_DESC cbd = {};
        cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbd.Usage = D3D11_USAGE_DYNAMIC;
        cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        cbd.MiscFlags = 0u;
        cbd.ByteWidth = sizeof(cb);
        cbd.StructureByteStride = 0u;
        D3D11_SUBRESOURCE_DATA csd = {};
        csd.pSysMem = &cb;

        HRESULT hr = m_pDevice->CreateBuffer(&cbd, &csd, &pConstantBuffer);
        if (FAILED(hr))
        {
            _com_error err(hr); // Create a _com_error object from the HRESULT
            std::wstring errorMessage = L"Failed to create constant buffer:\n";
            errorMessage += err.ErrorMessage(); // Append the error message

            // Display the error message in a message box
            MessageBoxW(
                nullptr,              // Owner window handle (nullptr for no owner)
                errorMessage.c_str(), // Message text
                L"Error",             // Message box title
                MB_ICONERROR | MB_OK  // Icon and buttons
            );

            // Optionally, handle the error further (e.g., log it, throw an exception, etc.)
        }
        // Create constant buffer
        m_pContext->VSSetConstantBuffers(0u, 1u, pConstantBuffer.GetAddressOf());

        std::cout << "PRINTING SAME COORDS?" << " (" << m_MainWindow->GetMousePosition()->x << " |" << m_MainWindow->GetMousePosition()->y << " )" << std::endl;
    }
//     VOID Graphics::CreateConstantBufferWithDirectXMathandMousePosition(float angle, LPPOINT MousePosition)
//     {

// //         std::cout << "PRINTING SAME COORDS?" << " (" << m_MainWindow->GetMousePosition()->x << " |" << m_MainWindow->GetMousePosition()->y << " )" << std::endl;

// //         // WINDOW SIZE MOUSE FOLLOWING FEATURE
// //         RECT rect;
// //         GetClientRect(m_hWnd, &rect);
// //         float width = static_cast<float>(rect.right - rect.left);
// //         float height = static_cast<float>(rect.bottom - rect.top);
// //         float normX = (static_cast<float>(MousePosition->x) / width) * 2 - 1;
// //         float normY = (-static_cast<float>(MousePosition->y) / height) * 2 + 1;
// //         // WINDOW SIZE MOUSE FOLLOWING FEATURE
// //         std::cout << "normX: " << normX << "    " << "normY: " << normY << std::endl;

// //         // Create constant buffer for transformation matrix
// //         struct ConstantBuffer
// //         {
// //             DirectX::XMMATRIX transform;
// //         };

// // #if SUPPRESS_ROTATION == 1
// //         angle = 0; // Suppress the circular rotation
// // #endif

// //         // TRANSFORMATION
// //         const ConstantBuffer cb =
// //             {
// //                 {DirectX::XMMatrixTranspose(
// //                     DirectX::XMMatrixRotationZ(angle * 3) *
// //                     DirectX::XMMatrixRotationX(angle * 3) *
// //                     DirectX::XMMatrixTranslation(normX, normY, 3.0f) *
// //                     // DirectX::XMMatrixScaling(1.0f, 1.0f, 1.0f) *
// //                     // DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, width / height, 0.1f, 10.0f)
// //                     DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5f, 10.0f))}};

// //         // Constant Buffer
// //         Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
// //         D3D11_BUFFER_DESC cbd = {};
// //         cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
// //         cbd.Usage = D3D11_USAGE_DYNAMIC;
// //         cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
// //         cbd.MiscFlags = 0u;
// //         cbd.ByteWidth = sizeof(cb);
// //         cbd.StructureByteStride = 0u;
// //         D3D11_SUBRESOURCE_DATA csd = {};
// //         csd.pSysMem = &cb;

// //         HRESULT hr = m_pDevice->CreateBuffer(&cbd, &csd, &pConstantBuffer);
// //         if (FAILED(hr))
// //         {
// //             _com_error err(hr); // Create a _com_error object from the HRESULT
// //             std::wstring errorMessage = L"Failed to create constant buffer:\n";
// //             errorMessage += err.ErrorMessage(); // Append the error message

// //             // Display the error message in a message box
// //             MessageBoxW(
// //                 nullptr,              // Owner window handle (nullptr for no owner)
// //                 errorMessage.c_str(), // Message text
// //                 L"Error",             // Message box title
// //                 MB_ICONERROR | MB_OK  // Icon and buttons
// //             );

// //             // Optionally, handle the error further (e.g., log it, throw an exception, etc.)
// //         }
// //         // Create constant buffer
// //         m_pContext->VSSetConstantBuffers(0u, 1u, pConstantBuffer.GetAddressOf());
//     }

//     VOID Graphics::DrawTestCube(float angle, LPPOINT MousePosition) // DrawTestHexagon function definition
//{
        // struct Vertex
        // {
        //     struct
        //     {
        //         float x, y, z; // Position
        //     } pos;
        //     struct
        //     {
        //         float r, g, b; // Added color components
        //     } color;
        // };
        // /** Setting viewport ***********************************************************/
        // RECT rect;
        // GetClientRect(m_hWnd, &rect);
        // float width = static_cast<float>(rect.right - rect.left);
        // float height = static_cast<float>(rect.bottom - rect.top);

        // // float normX = (static_cast<float>(MousePosition->x) / width) * 2 - 1;
        // // float normY = (-static_cast<float>(MousePosition->y) / height) * 2 + 1;

        // D3D11_VIEWPORT viewport;
        // viewport.Width = width;
        // viewport.Height = height;
        // viewport.MinDepth = 0.0f;
        // viewport.MaxDepth = 1.0f;
        // viewport.TopLeftX = 0;
        // viewport.TopLeftY = 0;
        // m_pContext->RSSetViewports(1u, &viewport);
        // /***********************************************************/
        // // const Vertex vertices[] =
        // // {
        // //     // Front face
        // //     {normX + 0.5f, 0.5f + normY, 0.5f, 1.0f, 0.0f, 0.0f},  // Top Right (Red)
        // //     {normX + 0.5f, -0.5f + normY, 0.5f, 0.0f, 1.0f, 0.0f}, // Bottom Right (Green)
        // //     {normX + -0.5f, -0.5f + normY, 0.5f, 0.0f, 0.0f, 1.0f}, // Bottom Left (Blue)
        // //     {normX + -0.5f, 0.5f + normY, 0.5f, 1.0f, 1.0f, 0.0f}, // Top Left (Yellow)

        // //     // Back face
        // //     {normX + 0.5f, 0.5f + normY, -0.5f, 1.0f, 0.0f, 1.0f}, // Top Right (Magenta)
        // //     {normX + 0.5f, -0.5f + normY, -0.5f, 0.0f, 1.0f, 1.0f}, // Bottom Right (Cyan)
        // //     {normX + -0.5f, -0.5f + normY, -0.5f, 1.0f, 1.0f, 1.0f}, // Bottom Left (White)
        // //     {normX + -0.5f, 0.5f + normY, -0.5f, 0.0f, 1.0f, 0.0f}, // Top Left (Black)
        // // };

        // const Vertex vertices[] =
        // {
        //     // Back face
        //     {0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 1.0f},   // Bottom right (Magenta)
        //     {0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 1.0f},    // Top Right (Cyan)
        //     {0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 1.0f},    // Top Left (White)
        //     {0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f},     // Top Right (Black)

        //     // Front face
        //     {-0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f},  // Bottom Left (Red)
        //     {-0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f},   // Bottom Right (Green)
        //     {-0.5f, 0.5f, -0.5f, 0.0f, 0.0f, 1.0f},   // Top Left (Blue)
        //     {-0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f},    // Top Right (Yellow)

        //     // 0,2,1, // -x
        //     // 1,2,3,

        //     // 4,5,6, // +x
        //     // 5,7,6,

        //     // 0,1,5, // -y
        //     // 0,5,4,

        //     // 2,6,7, // +y
        //     // 2,7,3,

        //     // 0,4,6, // -z
        //     // 0,6,2,

        //     // 1,3,7, // +z
        //     // 1,7,5,

        // };

        // /***********************************************************/

        // // Empty Vertex Buffer COM object
        // Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // // Buffer Descriptor
        // D3D11_BUFFER_DESC bd = {};
        // bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        // bd.Usage = D3D11_USAGE_DEFAULT;
        // bd.CPUAccessFlags = 0u;
        // bd.MiscFlags = 0u;
        // bd.ByteWidth = sizeof(vertices);
        // bd.StructureByteStride = sizeof(Vertex);
        // // Subresource Data
        // D3D11_SUBRESOURCE_DATA sd = {};
        // sd.pSysMem = vertices;

        // /***********************************************************/

        // /* Creating the Vertex Buffer with this function by passing:
        //  * the vertex buffer COM object
        //  * the buffer descriptor
        //  * and the subresource data
        //  */
        // m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // // we are setting the vertex buffer to the input assembler stage of the pipeline
        // // the GPU can access it during the draw call
        // const UINT stride = sizeof(Vertex);
        // const UINT offset = 0u;
        // m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        // // Indices for the cube vertices in the vertex buffer
        // const unsigned short indices[] =
        // {
        //     0,2,1, // -x
        //     1,2,3,

        //     4,5,6, // +x
        //     5,7,6,

        //     0,1,5, // -y
        //     0,5,4,

        //     2,6,7, // +y
        //     2,7,3,

        //     0,4,6, // -z
        //     0,6,2,

        //     1,3,7, // +z
        //     1,7,5,
        // };

        // Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
        // D3D11_BUFFER_DESC ibd = {};
        // ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        // ibd.Usage = D3D11_USAGE_DEFAULT;
        // ibd.CPUAccessFlags = 0u;
        // ibd.MiscFlags = 0u;
        // ibd.ByteWidth = sizeof(indices);
        // ibd.StructureByteStride = sizeof(unsigned short);
        // D3D11_SUBRESOURCE_DATA isd = {};
        // isd.pSysMem = indices;
        // m_pDevice->CreateBuffer(&ibd, &isd, &pIndexBuffer);

        // m_pContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0u);

        // // CreateConstantBuffer(angle);
        // CreateConstantBufferWithDirectXMathandMousePosition(angle, MousePosition);
        // /***********************************************************/

        // /***********************************************************/
        // /* Pixel Shader */
        // // Empty Pixel Shader COM object
        // Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        // // Blob for Pixel Shader
        // // Blob (Binary Large Object) is a data structure that holds compiled shader code
        // Microsoft::WRL::ComPtr<ID3DBlob> pBlob;

        // /***********************************************************/
        // // DYNAMIC PATH TESTING
        // // Get the path to the executable
        // wchar_t exePath[MAX_PATH];
        // GetModuleFileName(NULL, exePath, MAX_PATH);

        // // Remove the executable name to get the directory
        // std::wstring exeDir(exePath);
        // exeDir = exeDir.substr(0, exeDir.find_last_of(L"\\"));

        // // Construct the relative path to the shader files
        // std::wstring vertexShaderPath = exeDir + L"\\Shaders\\VertexShader.cso";
        // std::wstring pixelShaderPath = exeDir + L"\\Shaders\\PixelShader.cso";

        // // Compile the Pixel Shader file and check for errors
        // HRESULT hr = D3DReadFileToBlob(pixelShaderPath.c_str(), &pBlob);
        // if (FAILED(hr))
        // {
        //     MessageBox(nullptr, (L"Failed to load PixelShader.cso: " + pixelShaderPath).c_str(), L"Error", MB_OK);
        // }
        // /***********************************************************/
        // // DYNAMIC PATH TESTING

        // // Create the Pixel Shader
        // m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        // m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        // /* Vertex Shader */
        // // Empty Vertex Shader COM object
        // Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        // // Compile the Vertex Shader file and check for errors
        // hr = D3DReadFileToBlob(vertexShaderPath.c_str(), &pBlob);
        // if (FAILED(hr))
        // {
        //     MessageBox(nullptr, (L"Failed to load VertexShader.cso: " + vertexShaderPath).c_str(), L"Error", MB_OK);
        // }
        // // Create the Vertex Shader
        // m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        // // Set the Vertex Shader to the Input Assembler stage of the pipeline
        // // the GPU can access it during the draw call
        // m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        // // Input Layout
        // // The InputLayout in Direct3D 11 defines how the vertex data is interpreted by the input-assembler stage of the graphics pipeline.
        // // It specifies the format of the vertex data, including the types and order of the elements in each vertex, such as position, color, texture coordinates, normals, etc.
        // /* Purpose of InputLayout */
        // /* The InputLayout is used to describe the structure of the vertex data so that the GPU knows how to read and interpret the data correctly. It ensures that the vertex data in the vertex buffer matches the input expected by the vertex shader.
        //  */
        // Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        // const D3D11_INPUT_ELEMENT_DESC ied[] =
        // {
        //     // THE NAMES HAVE TO BE USED IN THE SHADER AS VARIABLES
        //     {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        //     {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT , D3D11_INPUT_PER_VERTEX_DATA, 0} // Added color input layout
        // };

        // m_pDevice->CreateInputLayout(
        //     ied, (UINT)std::size(ied),
        //     pBlob->GetBufferPointer(),
        //     pBlob->GetBufferSize(),
        //     &pInputLayout);

        // m_pContext->IASetInputLayout(pInputLayout.Get());
        // m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), nullptr);
        // m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        // // m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);

        // m_pContext->DrawIndexed((UINT)std::size(indices), 0u, 0u);
    //}


    VOID Graphics::CreateConstantBufferWithDirectXMathandMousePosition(float angle, LPPOINT MousePosition)
    {

        std::cout << "PRINTING SAME COORDS?" << " (" << m_MainWindow->GetMousePosition()->x << " |" << m_MainWindow->GetMousePosition()->y << " )" << std::endl;

        // WINDOW SIZE MOUSE FOLLOWING FEATURE
        RECT rect;
        GetClientRect(m_hWnd, &rect);
        float width = static_cast<float>(rect.right - rect.left);
        float height = static_cast<float>(rect.bottom - rect.top);
        float normX = (static_cast<float>(MousePosition->x) / width) * 2 - 1;
        float normY = (-static_cast<float>(MousePosition->y) / height) * 2 + 1;
        // WINDOW SIZE MOUSE FOLLOWING FEATURE
        std::cout << "normX: " << normX << "    " << "normY: " << normY << std::endl;

        // Create constant buffer for transformation matrix
        struct ConstantBuffer
        {
            DirectX::XMMATRIX transform;
        };

#if SUPPRESS_ROTATION == 1
        angle = 0; // Suppress the circular rotation
#endif

        // TRANSFORMATION
        const ConstantBuffer cb =
            {
                {DirectX::XMMatrixTranspose(
                    DirectX::XMMatrixRotationZ(angle * 3) *
                    DirectX::XMMatrixRotationX(angle * 3) *
                    DirectX::XMMatrixTranslation(normX, normY, 3.0f) *
                    // DirectX::XMMatrixScaling(1.0f, 1.0f, 1.0f) *
                    // DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, width / height, 0.1f, 10.0f)
                    DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5f, 10.0f))}};

        // Constant Buffer
        Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
        D3D11_BUFFER_DESC cbd = {};
        cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbd.Usage = D3D11_USAGE_DYNAMIC;
        cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        cbd.MiscFlags = 0u;
        cbd.ByteWidth = sizeof(cb);
        cbd.StructureByteStride = 0u;
        D3D11_SUBRESOURCE_DATA csd = {};
        csd.pSysMem = &cb;

        HRESULT hr = m_pDevice->CreateBuffer(&cbd, &csd, &pConstantBuffer);
        if (FAILED(hr))
        {
            _com_error err(hr); // Create a _com_error object from the HRESULT
            std::wstring errorMessage = L"Failed to create constant buffer:\n";
            errorMessage += err.ErrorMessage(); // Append the error message

            // Display the error message in a message box
            MessageBoxW(
                nullptr,              // Owner window handle (nullptr for no owner)
                errorMessage.c_str(), // Message text
                L"Error",             // Message box title
                MB_ICONERROR | MB_OK  // Icon and buttons
            );

            // Optionally, handle the error further (e.g., log it, throw an exception, etc.)
        }
        // bind constant buffer to vertex shader
        m_pContext->VSSetConstantBuffers(0u, 1u, pConstantBuffer.GetAddressOf());

        struct ConstantBuffer2
        {
            struct
            {
                float r;
                float g;
                float b;
                float a;
            }face_colors[6];
        };

        const ConstantBuffer2 cb2 =
        {
            {
                {1.0f, 0.0f, 0.0f}, // Front face (Red)
                {0.0f, 1.0f, 0.0f}, // Back face (Green)
                {0.0f, 0.0f, 1.0f}, // Top face (Blue)
                {1.0f, 1.0f, 0.0f}, // Bottom face (Yellow)
                {1.0f, 0.0f, 1.0f}, // Left face (Magenta)
                {0.0f, 1.0f, 1.0f}  // Right face (Cyan)
            }
        };


        Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer2;
        D3D11_BUFFER_DESC cbd2 = {};
        cbd2.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbd2.Usage = D3D11_USAGE_DYNAMIC;
        cbd2.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        cbd2.MiscFlags = 0u;
        cbd2.ByteWidth = sizeof(cb2);
        cbd2.StructureByteStride = 0u;
        D3D11_SUBRESOURCE_DATA csd2 = {};
        csd2.pSysMem = &cb2;
        hr = m_pDevice->CreateBuffer(&cbd2, &csd2, &pConstantBuffer2);
        if (FAILED(hr))
        {
            _com_error err(hr); // Create a _com_error object from the HRESULT
            std::wstring errorMessage = L"Failed to create constant buffer2:\n";
            errorMessage += err.ErrorMessage(); // Append the error message

            // Display the error message in a message box
            MessageBoxW(
                nullptr,              // Owner window handle (nullptr for no owner)
                errorMessage.c_str(), // Message text
                L"Error",             // Message box title
                MB_ICONERROR | MB_OK  // Icon and buttons
            );
        }
        // bind second constant buffer to pixel shader
        m_pContext->PSSetConstantBuffers(0u, 1u, pConstantBuffer2.GetAddressOf());

    }


    VOID Graphics::DrawTestCube(float angle, LPPOINT MousePosition) // DrawTestHexagon function definition
    {
        struct Vertex
        {
            struct
            {
                float x, y, z; // Position
            } pos;
        };
        /** Setting viewport ***********************************************************/
        RECT rect;
        GetClientRect(m_hWnd, &rect);
        float width = static_cast<float>(rect.right - rect.left);
        float height = static_cast<float>(rect.bottom - rect.top);

        // float normX = (static_cast<float>(MousePosition->x) / width) * 2 - 1;
        // float normY = (-static_cast<float>(MousePosition->y) / height) * 2 + 1;

        D3D11_VIEWPORT viewport;
        viewport.Width = width;
        viewport.Height = height;
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;
        viewport.TopLeftX = 0;
        viewport.TopLeftY = 0;
        m_pContext->RSSetViewports(1u, &viewport);
        /***********************************************************/
        // const Vertex vertices[] =
        // {
        //     // Front face
        //     {normX + 0.5f, 0.5f + normY, 0.5f, 1.0f, 0.0f, 0.0f},  // Top Right (Red)
        //     {normX + 0.5f, -0.5f + normY, 0.5f, 0.0f, 1.0f, 0.0f}, // Bottom Right (Green)
        //     {normX + -0.5f, -0.5f + normY, 0.5f, 0.0f, 0.0f, 1.0f}, // Bottom Left (Blue)
        //     {normX + -0.5f, 0.5f + normY, 0.5f, 1.0f, 1.0f, 0.0f}, // Top Left (Yellow)

        //     // Back face
        //     {normX + 0.5f, 0.5f + normY, -0.5f, 1.0f, 0.0f, 1.0f}, // Top Right (Magenta)
        //     {normX + 0.5f, -0.5f + normY, -0.5f, 0.0f, 1.0f, 1.0f}, // Bottom Right (Cyan)
        //     {normX + -0.5f, -0.5f + normY, -0.5f, 1.0f, 1.0f, 1.0f}, // Bottom Left (White)
        //     {normX + -0.5f, 0.5f + normY, -0.5f, 0.0f, 1.0f, 0.0f}, // Top Left (Black)
        // };

        const Vertex vertices[] =
            {
                // Back face
                {0.5f, -0.5f, -0.5f}, // Bottom right (Magenta)
                {0.5f, -0.5f, 0.5f},  // Top Right (Cyan)
                {0.5f, 0.5f, -0.5f},  // Top Left (White)
                {0.5f, 0.5f, 0.5f},   // Top Right (Black)

                // Front face
                {-0.5f, -0.5f, -0.5f}, // Bottom Left (Red)
                {-0.5f, -0.5f, 0.5f},  // Bottom Right (Green)
                {-0.5f, 0.5f, -0.5f},  // Top Left (Blue)
                {-0.5f, 0.5f, 0.5f},   // Top Right (Yellow)

            };

        /***********************************************************/

        // Empty Vertex Buffer COM object
        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // Buffer Descriptor
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        /***********************************************************/

        /* Creating the Vertex Buffer with this function by passing:
         * the vertex buffer COM object
         * the buffer descriptor
         * and the subresource data
         */
        m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);

        // Indices for the cube vertices in the vertex buffer
        const unsigned short indices[] =
            {
                0,
                2,
                1, // -x
                1,
                2,
                3,

                4,
                5,
                6, // +x
                5,
                7,
                6,

                0,
                1,
                5, // -y
                0,
                5,
                4,

                2,
                6,
                7, // +y
                2,
                7,
                3,

                0,
                4,
                6, // -z
                0,
                6,
                2,

                1,
                3,
                7, // +z
                1,
                7,
                5,
            };

        Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
        D3D11_BUFFER_DESC ibd = {};
        ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibd.Usage = D3D11_USAGE_DEFAULT;
        ibd.CPUAccessFlags = 0u;
        ibd.MiscFlags = 0u;
        ibd.ByteWidth = sizeof(indices);
        ibd.StructureByteStride = sizeof(unsigned short);
        D3D11_SUBRESOURCE_DATA isd = {};
        isd.pSysMem = indices;
        m_pDevice->CreateBuffer(&ibd, &isd, &pIndexBuffer);

        m_pContext->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0u);

        // CreateConstantBuffer(angle);
        CreateConstantBufferWithDirectXMathandMousePosition(angle, MousePosition);
        /***********************************************************/

        /***********************************************************/
        /* Pixel Shader */
        // Empty Pixel Shader COM object
        Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
        // Blob for Pixel Shader
        // Blob (Binary Large Object) is a data structure that holds compiled shader code
        Microsoft::WRL::ComPtr<ID3DBlob> pBlob;

        /***********************************************************/
        // DYNAMIC PATH TESTING
        // Get the path to the executable
        wchar_t exePath[MAX_PATH];
        GetModuleFileName(NULL, exePath, MAX_PATH);

        // Remove the executable name to get the directory
        std::wstring exeDir(exePath);
        exeDir = exeDir.substr(0, exeDir.find_last_of(L"\\"));

        // Construct the relative path to the shader files
        std::wstring vertexShaderPath = exeDir + L"\\Shaders\\VertexShader.cso";
        std::wstring pixelShaderPath = exeDir + L"\\Shaders\\PixelShader.cso";

        // Compile the Pixel Shader file and check for errors
        HRESULT hr = D3DReadFileToBlob(pixelShaderPath.c_str(), &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, (L"Failed to load PixelShader.cso: " + pixelShaderPath).c_str(), L"Error", MB_OK);
        }
        /***********************************************************/
        // DYNAMIC PATH TESTING

        // Create the Pixel Shader
        m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        /* Vertex Shader */
        // Empty Vertex Shader COM object
        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        // Compile the Vertex Shader file and check for errors
        hr = D3DReadFileToBlob(vertexShaderPath.c_str(), &pBlob);
        if (FAILED(hr))
        {
            MessageBox(nullptr, (L"Failed to load VertexShader.cso: " + vertexShaderPath).c_str(), L"Error", MB_OK);
        }
        // Create the Vertex Shader
        m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
        // Set the Vertex Shader to the Input Assembler stage of the pipeline
        // the GPU can access it during the draw call
        m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

        // Input Layout
        // The InputLayout in Direct3D 11 defines how the vertex data is interpreted by the input-assembler stage of the graphics pipeline.
        // It specifies the format of the vertex data, including the types and order of the elements in each vertex, such as position, color, texture coordinates, normals, etc.
        /* Purpose of InputLayout */
        /* The InputLayout is used to describe the structure of the vertex data so that the GPU knows how to read and interpret the data correctly. It ensures that the vertex data in the vertex buffer matches the input expected by the vertex shader.
         */
        Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
        const D3D11_INPUT_ELEMENT_DESC ied[] =
            {
                // THE NAMES HAVE TO BE USED IN THE SHADER AS VARIABLES
                {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}
            };

        m_pDevice->CreateInputLayout(
            ied, (UINT)std::size(ied),
            pBlob->GetBufferPointer(),
            pBlob->GetBufferSize(),
            &pInputLayout);

        m_pContext->IASetInputLayout(pInputLayout.Get());
        m_pContext->OMSetRenderTargets(1u, m_pTarget.GetAddressOf(), nullptr);
        m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        // m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);

        m_pContext->DrawIndexed((UINT)std::size(indices), 0u, 0u);
    }

} // end namespace GGengine
