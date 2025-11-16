#include "ImageLoader.h"

#include <algorithm>

const std::vector<ImageLoader::GUID_to_DXGI> ImageLoader::s_lookupTable =
{
    { GUID_WICPixelFormat32bppBGRA,  DXGI_FORMAT_B8G8R8A8_UNORM },
    { GUID_WICPixelFormat32bppPBGRA, DXGI_FORMAT_B8G8R8A8_UNORM }, 

    { GUID_WICPixelFormat32bppRGBA,  DXGI_FORMAT_R8G8B8A8_UNORM },
    { GUID_WICPixelFormat32bppPRGBA, DXGI_FORMAT_R8G8B8A8_UNORM },

    { GUID_WICPixelFormat32bppBGR,   DXGI_FORMAT_B8G8R8X8_UNORM },
    { GUID_WICPixelFormat32bppBGR,   DXGI_FORMAT_B8G8R8X8_UNORM }, 

    { GUID_WICPixelFormat64bppRGBA,  DXGI_FORMAT_R16G16B16A16_UNORM },
    { GUID_WICPixelFormat64bppPRGBA, DXGI_FORMAT_R16G16B16A16_UNORM },

    { GUID_WICPixelFormat8bppGray,   DXGI_FORMAT_R8_UNORM },
    { GUID_WICPixelFormat16bppGray,  DXGI_FORMAT_R16_UNORM },
};


bool ImageLoader::LoadImageFromDisk(const std::filesystem::path& imagePath, ImageData& data)
{
    ComPointer<IWICImagingFactory> wicFactory;
    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wicFactory));
    if (FAILED(hr)) return false;

    ComPointer<IWICStream> wicStream;
    if (FAILED(wicFactory->CreateStream(&wicStream))) return false;
    if (FAILED(wicStream->InitializeFromFilename(imagePath.wstring().c_str(), GENERIC_READ))) return false;

    ComPointer<IWICBitmapDecoder> decoder;
    if (FAILED(wicFactory->CreateDecoderFromStream(
        wicStream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder))) return false;

    ComPointer<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, &frame))) return false;

    if (FAILED(frame->GetSize(&data.width, &data.height))) return false;

    ComPointer<IWICFormatConverter> conv;
    if (FAILED(wicFactory->CreateFormatConverter(&conv))) return false;
    if (FAILED(conv->Initialize(
        frame,
        GUID_WICPixelFormat32bppBGRA,       // Å¸°Ù Æ÷¸Ë
        WICBitmapDitherTypeNone,
        nullptr, 0.0, WICBitmapPaletteTypeCustom))) return false;

    data.wicPixelFormat = GUID_WICPixelFormat32bppBGRA;
    data.giPixelFormat = DXGI_FORMAT_B8G8R8A8_UNORM;
    data.bpp = 32;
    data.cc = 4;

    const UINT stride = 4u * data.width;
    const UINT size = stride * data.height;
    data.data.resize(size);

    WICRect rc{ 0, 0, (INT)data.width, (INT)data.height };
    if (FAILED(conv->CopyPixels(&rc, stride, size, (BYTE*)data.data.data()))) return false;

    return true;
}
