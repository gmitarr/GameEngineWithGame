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
    VertexBuffer(Graphics &graphics, const std::vector<V> &vertices, bool dynamic = false)
        : dataSize(sizeof(V)), bufferSize(static_cast<UINT>(sizeof(V) * vertices.size())), m_dynamic(dynamic)
    {
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = m_dynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = m_dynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = bufferSize;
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

    template <typename V>
    void Update(Graphics& graphics, const std::vector<V>& vertices) noexcept
    {
        if (!m_dynamic || vertices.size() * sizeof(V) != bufferSize)
            return;

        D3D11_MAPPED_SUBRESOURCE mapped = {};
        if (SUCCEEDED(GetContext(graphics)->Map(m_pVertexBuffer.Get(), 0u,
                                                D3D11_MAP_WRITE_DISCARD, 0u, &mapped)))
        {
            memcpy(mapped.pData, vertices.data(), bufferSize);
            GetContext(graphics)->Unmap(m_pVertexBuffer.Get(), 0u);
        }
    }

    VOID Bind(Graphics &graphics) noexcept
    {
        GetContext(graphics)->IASetVertexBuffers(0u, 1u, m_pVertexBuffer.GetAddressOf(), &m_stride, &m_offset);
    }
    private:

    Microsoft::WRL::ComPtr<ID3D11Buffer> m_pVertexBuffer;
    UINT dataSize;
    UINT bufferSize;
    UINT m_stride;
    UINT m_offset;
    bool m_dynamic;

};
}