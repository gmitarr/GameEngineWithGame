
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
#include "InputLayout.h"


/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/


namespace GGengine
{

    InputLayout::InputLayout(Graphics &graphics, const std::vector<D3D11_INPUT_ELEMENT_DESC> &ied, ID3DBlob  *VertexShaderByteCode)
    {

    GetDevice(graphics)->CreateInputLayout(
        ied.data(), 
        (UINT)std::size(ied),
        VertexShaderByteCode->GetBufferPointer(),
        VertexShaderByteCode->GetBufferSize(),
        &m_pInputLayout);

    }

    VOID InputLayout::Bind(Graphics &graphics) noexcept
    {
        GetContext(graphics)->IASetInputLayout(m_pInputLayout.Get());
    }

}

/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/
