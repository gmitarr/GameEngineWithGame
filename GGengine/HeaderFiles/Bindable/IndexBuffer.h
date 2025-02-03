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

/* INCLUDES ***************************************************************************************/
#include "IBindable.h"
/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/


class VertexBuffer : public IBindable
{
    public:
    template <typename Vertex>
    VertexBuffer(Graphics &graphics, Vertex vertices ) 
    {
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
        m_pDevice->CreateBuffer(&bd, &sd, &m_pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
    }
    private:

    Microsoft::WRL::ComPtr<D3D11Buffer> m_pConstantBuffer;
    UINT dataSize;

};
