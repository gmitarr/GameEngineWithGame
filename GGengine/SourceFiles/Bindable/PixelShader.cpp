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
#include "PixelShader.h"

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* PROTOTYPES *************************************************************************************/

/* VARIABLES **************************************************************************************/

/* PUBLIC METHODES ********************************************************************************/

std::wstring FindExePath();


 // m_path = FindExePath();
// m_path = m_path + L"\\Shaders\\VertexShader.cso";
namespace GGengine
{
    PixelShader::PixelShader(Graphics &graphics, std::wstring path)
    {
        // std::wstring temp = FindExePath();
        m_path = FindExePath();
        m_path = m_path + path;

        HRESULT hr = D3DReadFileToBlob(m_path.c_str(), &m_pBlob);
        CHECK_HRESULT(hr, L"Failed to load PixelShader.cso: " + m_path);

        GetDevice(graphics)->CreatePixelShader
        (
        m_pBlob->GetBufferPointer(),
        m_pBlob->GetBufferSize(), 
        nullptr, 
        &m_pPixelShader
        );

    }

    VOID PixelShader::Bind(Graphics &graphics) noexcept 
    {
        GetContext(graphics)->PSSetShader(m_pPixelShader.Get(), 0, 0);
    }
}


/* PROTECTED METHODES *****************************************************************************/

/* PRIVATE METHODES *******************************************************************************/

/* EXTERNAL FUNCTIONS *****************************************************************************/

/* INTERNAL FUNCTIONS *****************************************************************************/