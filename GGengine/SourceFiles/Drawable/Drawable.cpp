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
#include "Drawable.h"
#include "IndexBuffer.h"
#include <cassert>
#include <typeinfo>
/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/



namespace GGengine
{
    VOID IDrawable::Draw(Graphics &graphics) const noexcept
    {
        for (auto &b : m_binds )
        {
            b->Bind(graphics);
        }
        graphics.DrawIndexed(m_pIndexBuffer->GetCount());
    }


    VOID IDrawable::AddBind(std::unique_ptr<IBindable> bind) noexcept
    {
        m_binds.push_back(std::move(bind));
    }

    VOID IDrawable::AddIndexBuffer(std::unique_ptr<class IndexBuffer> ibuf) noexcept
    {
        m_pIndexBuffer = ibuf.get();
        m_binds.push_back(std::move(ibuf));
    }
} // GGengine


/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/