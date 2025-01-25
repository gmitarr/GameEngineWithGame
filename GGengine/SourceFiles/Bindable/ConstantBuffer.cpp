/***************************************************************************************************
 * (c) Technische Hochschule Ulm, Prittwitzstraße 10, 89075 Ulm
 **************************************************************************************************/
/**
@addtogroup Gruppe 2
@{
@file       Xxxxx.cpp

Enter short description here.

For a detailed description see the detailed description in @ref Xxxxx.h

* @}
***************************************************************************************************/

/* INCLUDES ***************************************************************************************/
#include "ConstantBuffer.h"

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/


using namespace GGengine;
template <typename C>
ConstantBuffer<C>::ConstantBuffer(Graphics &graphics, const C &data) : dataSize(sizeof(C))
{
    // Constant Buffer
    Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
    D3D11_BUFFER_DESC cbd = {};
    cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbd.Usage = D3D11_USAGE_DYNAMIC;
    cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    cbd.MiscFlags = 0u;
    cbd.ByteWidth = dataSize;
    cbd.StructureByteStride = 0u;
    D3D11_SUBRESOURCE_DATA csd = {};
    csd.pSysMem = &cb;

    HRESULT hr = m_pDevice->CreateBuffer(&cbd, &csd, &pConstantBuffer);
    CHECK_HRESULT(hr, L"Failed to create constant buffer");
    // Create constant buffer
    m_pContext->VSSetConstantBuffers(0u, 1u, pConstantBuffer.GetAddressOf());
}

/**************************************************************************************************/

/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/