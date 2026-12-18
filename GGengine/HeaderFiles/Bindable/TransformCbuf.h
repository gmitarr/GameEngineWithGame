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
#include "IDrawable.h"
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
        //In C++ Klassen sind alle Mitglieder 
        // standardmäßig private, wenn du keine Sichtbarkeitsmodifikatoren (public:, protected: oder private:) angibst.
        private:
        struct TransformData
        {
            DirectX::XMMATRIX transform;
            DirectX::XMMATRIX modelView;
        };

        VertexConstantBuffer<TransformData> m_VertexConstantBuffer;
        const IDrawable &m_parent;

        public:
        TransformCbuf(Graphics &graphics, const IDrawable& parent);
        VOID Bind(Graphics &graphics) noexcept override;

    };

}



/* PROTOTYPES *************************************************************************************/



