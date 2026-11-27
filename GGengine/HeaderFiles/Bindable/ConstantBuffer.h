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
    template <typename C>
    class ConstantBuffer : public IBindable
    {
        // Wir müssen dem Compiler sagen dass diese Variablen und Methoden Teil der Klasse sind, von welcher geerbt wird.
        // Oder wir nutzen this->
    public:
        ConstantBuffer(Graphics &graphics, const C &data) : dataSize(sizeof(C))
        {
            // Constant Buffer
            D3D11_BUFFER_DESC cbd = {};
            cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            cbd.Usage = D3D11_USAGE_DYNAMIC;
            cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
            cbd.MiscFlags = 0u;
            cbd.ByteWidth = dataSize;
            cbd.StructureByteStride = 0u;

            D3D11_SUBRESOURCE_DATA csd = {};
            csd.pSysMem = &data;

            HRESULT hr = this->GetDevice(graphics)->CreateBuffer(&cbd, &csd, &m_pConstantBuffer);
            CHECK_HRESULT(hr, L"Failed to create constant buffer");
        }
        VOID Update(Graphics &graphics, const C &consts)
        {
            D3D11_MAPPED_SUBRESOURCE msr;
            HRESULT hr = this->GetContext(graphics)->Map(m_pConstantBuffer.Get(), 0u, D3D11_MAP_WRITE_DISCARD, 0u, &msr);
            CHECK_HRESULT(hr, L"Failed to map constant buffer");
            memcpy(msr.pData, &consts, dataSize);
            this->GetContext(graphics)->Unmap(m_pConstantBuffer.Get(), 0u);
        }
        
        ConstantBuffer(Graphics &graphics) : dataSize(sizeof(C))
        {
            D3D11_BUFFER_DESC cbd = {};
            cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            cbd.Usage = D3D11_USAGE_DYNAMIC;
            cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
            cbd.MiscFlags = 0u;
            cbd.ByteWidth = dataSize;
            cbd.StructureByteStride = 0u;

            HRESULT hr = this->GetDevice(graphics)->CreateBuffer(&cbd, nullptr, &m_pConstantBuffer);
        }

    protected:
        Microsoft::WRL::ComPtr<ID3D11Buffer> m_pConstantBuffer;
        UINT dataSize;
    };

    /* VertexConstantBuffer *************************************************************************************/

    template <typename C>
    class VertexConstantBuffer : public ConstantBuffer<C>
    {
        // Wir müssen dem Compiler sagen dass diese Variablen und Methoden Teil der Klasse sind, von welcher geerbt wird.
        // Oder wir nutzen this->   Dies liegt am template
        // using IBindable::GetContext;
        // using ConstantBuffer<C>::m_pConstantBuffer;
    public:
        // So würde der Konstruktor aussehen wenn wir zusätzliche Parameter für die abgeleitete Klasse verarbeiten müssten.
        // VertexConstantBuffer(Graphics &graphics, const C &data, Datentyp ZusätzlicherParameter) : ConstantBuffer::ConstantBuffer(Graphics &graphics, const C &data), zusätzlicheVariable(ZusätzlicherParameter)
        using ConstantBuffer<C>::ConstantBuffer;
        // using ConstantBuffer<C>::Update;

        VOID Bind(Graphics &graphics) noexcept override { this->GetContext(graphics)->VSSetConstantBuffers(0u, 1u, this->m_pConstantBuffer.GetAddressOf()); }
    };

    /* PixelConstantBuffer *************************************************************************************/

    template <typename C>
    class PixelConstantBuffer : public ConstantBuffer<C>
    {
        
    public:
        PixelConstantBuffer(Graphics &graphics, const C &data, UINT slot = 0u)
            : ConstantBuffer<C>(graphics, data), m_slot(slot)
        {}

        PixelConstantBuffer(Graphics &graphics, UINT slot = 0u)
            : ConstantBuffer<C>(graphics), m_slot(slot)
        {}

        VOID Bind(Graphics &graphics) noexcept override { this->GetContext(graphics)->PSSetConstantBuffers(m_slot, 1u, this->m_pConstantBuffer.GetAddressOf()); }

    private:
        UINT m_slot;

    };

} // end namespace GGengine

    /* PROTOTYPES *************************************************************************************/
