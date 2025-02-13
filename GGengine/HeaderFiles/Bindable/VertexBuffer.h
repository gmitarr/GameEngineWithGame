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
class GGENGINE_API VertexBuffer : public IBindable
{
    public:
    template <typename V>
    VertexBuffer(Graphics &graphics, const std::vector<V> &vertices) : dataSize(sizeof(V))
    {
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = UINT (dataSize * vertices.size() );
        bd.StructureByteStride = dataSize;
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices.data();
        GetDevice(graphics)->CreateBuffer(&bd, &sd, &m_pVertexBuffer);
        // GGengine::IBindable::GetDevice(graphics)->CreateBuffer(&bd, &sd, &m_pVertexBuffer)

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        m_stride = dataSize;
        m_offset = 0u;
    }

    VOID Bind(Graphics &graphics) noexcept
    {
        GetContext(graphics)->IASetVertexBuffers(0u, 1u, m_pVertexBuffer.GetAddressOf(), &m_stride, &m_offset);
    }
    private:

    Microsoft::WRL::ComPtr<ID3D11Buffer> m_pVertexBuffer;
    UINT dataSize;
    UINT m_stride;
    UINT m_offset;

};
}