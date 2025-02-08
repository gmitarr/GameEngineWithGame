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
#include "VertexShader.h"

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/

std::string FindExePath();

namespace GGengine
{
    VertexShader::VertexShader(Graphics &graphics, std::string &path)
    {
        m_path = FindExePath();
        m_path = m_path + L"\\Shaders\\VertexShader.cso";

        HRESULT hr = D3DReadFileToBlob(m_path.c_str(), &m_pBlob);
        CHECK_HRESULT(hr, L"Failed to load PixelShader.cso: " + m_path);

        GetDevice(graphics)->CreateVertexShader
        (
        m_pBlob->GetBufferPointer(),
        m_pBlob->GetBufferSize(), 
        nullptr, 
        &m_pVertexShader
        );

    }

    VOID VertexShader::Bind(Graphics &graphics)
    {
        GetContext(graphics)->VSSetShader(m_pVertexShader.Get(), 0, 0);
    }
}


/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/