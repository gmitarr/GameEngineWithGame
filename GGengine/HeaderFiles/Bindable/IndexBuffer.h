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
class IndexBuffer : public IBindable 
{
    public:
    IndexBuffer(Graphics &graphics, const std::vector<unsigned short> &indices); 
    VOID Bind(Graphics &graphics) noexcept {return this->GetContext(graphics)->IASetIndexBuffer(m_pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0u);}

    private:
    
    protected:

    UINT m_indexCount;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_pIndexBuffer;
};

}