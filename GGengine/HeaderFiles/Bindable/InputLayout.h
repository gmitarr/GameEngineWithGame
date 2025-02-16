/***************************************************************************************************
 * (c) Gmitar / Chilly Youtube / Olympus Youtube
 **************************************************************************************************/
/**
@addtogroup GGengine
@{
@file       .h

Enter short description here.

Enter detailed description here.
* @}
***************************************************************************************************/
#pragma once
/* INCLUDES ***************************************************************************************/
#include "IBindable.h"

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

namespace GGengine
{

    class GGENGINE_API InputLayout : public IBindable
    {
        public:
        InputLayout(Graphics &graphics, const std::vector<D3D11_INPUT_ELEMENT_DESC> &ied, ID3DBlob  *VertexShaderByteCode);
        VOID Bind(Graphics &graphics) noexcept override ;

        private:
        Microsoft::WRL::ComPtr<ID3D11InputLayout> m_pInputLayout;


    };
}
//         // Blob for Pixel Shader
//         // Blob (Binary Large Object) is a data structure that holds compiled shader code
//         Microsoft::WRL::ComPtr<ID3DBlob> pBlob;

//         /***********************************************************/
//         std::wstring exeDir;
//         exeDir = FindExePath();
//         /***********************************************************/
//         // Construct the relative path to the shader files
//         std::wstring vertexShaderPath = exeDir + L"\\Shaders\\VertexShader.cso";
//         std::wstring pixelShaderPath = exeDir + L"\\Shaders\\PixelShader.cso";

//         // Compile the Pixel Shader file and check for errors
//         HRESULT hr = D3DReadFileToBlob(pixelShaderPath.c_str(), &pBlob);
//         CHECK_HRESULT(hr, L"Failed to load PixelShader.cso: " + pixelShaderPath);
//         /***********************************************************/

//         // CREATE PIXEL SHADER
//         m_pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);
//         m_pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);

//         /* Vertex Shader */
//         // Empty Vertex Shader COM object
//         Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
//         // Compile the Vertex Shader file and check for errors
//         hr = D3DReadFileToBlob(vertexShaderPath.c_str(), &pBlob);
//         CHECK_HRESULT(hr, L"Failed to load VertexShader.cso: " + vertexShaderPath);
//         // Create the Vertex Shader
//         m_pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);
//         // Set the Vertex Shader to the Input Assembler stage of the pipeline
//         // the GPU can access it during the draw call
//         m_pContext->VSSetShader(pVertexShader.Get(), 0, 0);

// Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
// const D3D11_INPUT_ELEMENT_DESC ied[] =
//     {
//         // THE NAMES HAVE TO BE USED IN THE SHADER AS VARIABLES
//         {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}};

// m_pDevice->CreateInputLayout(
//     ied, (UINT)std::size(ied),
//     pBlob->GetBufferPointer(),
//     pBlob->GetBufferSize(),
//     &pInputLayout);

// m_pContext->IASetInputLayout(pInputLayout.Get());