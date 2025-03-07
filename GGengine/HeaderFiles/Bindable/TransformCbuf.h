/***************************************************************************************************
 * (c) Olympus Youtube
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
#include "Drawable.h"
#include "ConstantBuffer.h"
/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/


namespace GGengine
{
    class GGENGINE_API TransformCbuf : public IBindable
    {
        TransformCbuf(Graphics &graphics, const IDrawable& parent);
        VOID Bind(Graphics &graphics) noexcept override;

        private:
        VertexConstantBuffer<DirectX::XMMATRIX> m_VertexConstantBuffer;
        const IDrawable &m_parent;
    };

}



/* PROTOTYPES *************************************************************************************/



