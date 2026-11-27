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
#include <vector>

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

namespace GGengine 
{


    class GGENGINE_API IndexBuffer : public IBindable 
    {
        public:
        IndexBuffer(Graphics &graphics, const std::vector<unsigned short> &indices);
        IndexBuffer(Graphics &graphics, const std::vector<unsigned int> &indices);
        void Bind(Graphics &graphics) noexcept override;
        UINT GetCount() const noexcept { return m_indexCount; };


        private:

        protected:

        UINT m_indexCount;
        DXGI_FORMAT m_format;
        Microsoft::WRL::ComPtr<ID3D11Buffer> m_pIndexBuffer;
        
    };

}