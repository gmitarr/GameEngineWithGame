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
#include "IndexBuffer.h"

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/

/**************************************************************************************************/
namespace GGengine
{
    IndexBuffer::IndexBuffer(Graphics &graphics, const std::vector<unsigned short> &indices) : m_indexCount( (UINT)indices.size() )
    {
        D3D11_BUFFER_DESC ibd = {};
        ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibd.Usage = D3D11_USAGE_DEFAULT;
        ibd.CPUAccessFlags = 0u;
        ibd.MiscFlags = 0u;
        ibd.ByteWidth =UINT( m_indexCount * sizeof(unsigned short));
        ibd.StructureByteStride = sizeof(unsigned short);
        D3D11_SUBRESOURCE_DATA isd = {};
        isd.pSysMem = indices.data();

        GetDevice(graphics)->CreateBuffer(&ibd, &isd, &m_pIndexBuffer);

        
    }

    VOID IndexBuffer::Bind(Graphics &graphics) noexcept
    {
        GetContext(graphics)->IASetIndexBuffer(m_pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0u);

    }
}

/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/