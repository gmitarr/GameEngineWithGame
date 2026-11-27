#include "Texture.h"

#include <wincodec.h>
#include <fstream>
#include <filesystem>
#include <stdexcept>

#pragma comment(lib, "windowscodecs.lib")

namespace GGengine
{
    Texture::Texture(Graphics& graphics, const std::wstring& path)
    {
        std::filesystem::path texturePath(path);
        if (!texturePath.is_absolute())
        {
            wchar_t exePath[MAX_PATH] = {};
            GetModuleFileNameW(nullptr, exePath, MAX_PATH);
            texturePath = std::filesystem::path(exePath).parent_path() / texturePath;
        }

        Microsoft::WRL::ComPtr<IWICImagingFactory> factory;
        HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(&factory));
        if (FAILED(hr))
            throw std::runtime_error("Failed to create WIC imaging factory");

        Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
        hr = factory->CreateDecoderFromFilename(texturePath.c_str(), nullptr, GENERIC_READ,
                                                WICDecodeMetadataCacheOnLoad, &decoder);
        if (FAILED(hr))
            throw std::runtime_error("Failed to open texture: " + texturePath.string());

        Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame(0, &frame);
        if (FAILED(hr))
            throw std::runtime_error("Failed to read texture frame: " + texturePath.string());

        Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
        hr = factory->CreateFormatConverter(&converter);
        if (FAILED(hr))
            throw std::runtime_error("Failed to create WIC format converter");

        hr = converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA,
                                   WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom);
        if (FAILED(hr))
            throw std::runtime_error("Failed to convert texture: " + texturePath.string());

        UINT width = 0;
        UINT height = 0;
        converter->GetSize(&width, &height);

        const UINT stride = width * 4;
        std::vector<BYTE> pixels(static_cast<size_t>(stride) * height);
        hr = converter->CopyPixels(nullptr, stride, static_cast<UINT>(pixels.size()), pixels.data());
        if (FAILED(hr))
            throw std::runtime_error("Failed to copy texture pixels: " + texturePath.string());

        D3D11_TEXTURE2D_DESC textureDesc = {};
        textureDesc.Width = width;
        textureDesc.Height = height;
        textureDesc.MipLevels = 1;
        textureDesc.ArraySize = 1;
        textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        textureDesc.SampleDesc.Count = 1;
        textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
        textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

        D3D11_SUBRESOURCE_DATA textureData = {};
        textureData.pSysMem = pixels.data();
        textureData.SysMemPitch = stride;

        Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
        hr = GetDevice(graphics)->CreateTexture2D(&textureDesc, &textureData, &texture);
        if (FAILED(hr))
            throw std::runtime_error("Failed to create texture: " + texturePath.string());

        hr = GetDevice(graphics)->CreateShaderResourceView(texture.Get(), nullptr, &m_pTextureView);
        if (FAILED(hr))
            throw std::runtime_error("Failed to create texture view: " + texturePath.string());

        D3D11_SAMPLER_DESC samplerDesc = {};
        samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.MinLOD = 0.0f;
        samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

        hr = GetDevice(graphics)->CreateSamplerState(&samplerDesc, &m_pSampler);
        if (FAILED(hr))
            throw std::runtime_error("Failed to create texture sampler");
    }

    void Texture::Bind(Graphics& graphics) noexcept
    {
        GetContext(graphics)->PSSetShaderResources(0, 1, m_pTextureView.GetAddressOf());
        GetContext(graphics)->PSSetSamplers(0, 1, m_pSampler.GetAddressOf());
    }
}
