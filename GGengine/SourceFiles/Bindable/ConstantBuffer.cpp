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
    csd.pSysMem = data;
    
    HRESULT hr = GetDevice(graphics)->CreateBuffer(&cbd, &csd, &pConstantBuffer);
    CHECK_HRESULT(hr, L"Failed to create constant buffer");
    // Create constant buffer
}
template <typename C>
VOID ConstantBuffer<C>::Update(Graphics &graphics, const C &consts) 
{
    D3D11_MAPPED_SUBRESOURCE msr;
    HRESULT hr = graphics.GetContext()->Map(m_pConstantBuffer.Get(), 0u, D3D11_MAP_WRITE_DISCARD, 0u, &msr);
    CHECK_HRESULT(hr, L"Failed to map constant buffer");
    memcpy(msr.pData, &consts, dataSize);
    graphics.GetContext()->Unmap(m_pConstantBuffer.Get(), 0u);
}

/**************************************************************************************************/

/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/