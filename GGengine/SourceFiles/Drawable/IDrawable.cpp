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
#include "IDrawable.h"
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
        BindAll(graphics);
        graphics.DrawIndexed(m_pIndexBuffer->GetCount());
    }

    VOID IDrawable::BindAll(Graphics &graphics) const noexcept
    {
        for (const auto& bind : m_binds)
            bind->Bind(graphics);
    }


    // Assert logic is inverted. When statement is false, the programm terminates with the message
    VOID IDrawable::AddBind(std::unique_ptr<IBindable> bind) noexcept
    {
        assert("MUST use AddIndexBufer to bind index buffer" && typeid(*bind) != typeid(IndexBuffer));
        m_binds.push_back(std::move(bind));
    }

    VOID IDrawable::AddIndexBuffer(std::unique_ptr<class IndexBuffer> ibuf) noexcept
    {
        assert("Attempting to add index buffer a second time" && m_pIndexBuffer == nullptr );
        m_pIndexBuffer = ibuf.get();
        m_binds.push_back(std::move(ibuf));
    }
} // GGengine


/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/