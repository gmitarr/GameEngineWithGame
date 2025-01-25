#include "Graphics.h"
#include "ErrorHandler.h"

namespace GGengine
{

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
        CHECK_HRESULT(hr, L"Failed to load PixelShader.cso");
        // Create the Pixel Shader
        m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
        m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

        /* Vertex Shader */
        // Empty Vertex Shader COM object
        Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
        hr = D3DReadFileToBlob(L"C:/Exercises/CPP/GameEngineWithGame/build/Debug/Shaders/VertexShaderTriangle.cso", &pBlob);
        CHECK_HRESULT(hr, L"Failed to load VertexShader.cso");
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

}