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
#ifndef IBINDABLE_H
#define IBINDABLE_H
 /* INCLUDES ***************************************************************************************/
#include "Graphics.h"

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/


using namespace GGengine;

class IBindable 
{
    public:
        virtual void Bind(Graphics &graphics) noexcept = 0;
        virtual ~IBindable() = default;

        protected:
            static ID3D11DeviceContext *GetContext(Graphics &graphics) noexcept;
            static ID3D11Device *GetDevice(Graphics &graphics) noexcept;
};


/* PROTOTYPES *************************************************************************************/

#endif // IBINDABLE_H
