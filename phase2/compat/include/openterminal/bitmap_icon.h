#pragma once

#include <Windows.Graphics.Imaging.Interop.h>
#include <shlobj.h>
#include <wil/resource.h>
#include <string>
#include <string_view>
#include <utility>
#include <winrt/Windows.UI.Xaml.Media.h>

#ifdef WINRT_LEAN_AND_MEAN
// Lean projections omit the producer for this methodless marker interface.
namespace winrt::impl
{
    template<typename D>
    struct produce<D, winrt::Windows::UI::Xaml::Media::IImageSource> :
        produce_base<D, winrt::Windows::UI::Xaml::Media::IImageSource> {};
}
#endif

// OpenXAML can read an IWICBitmap through ISoftwareBitmapNative. Keep that
// interface on the projected image source itself. The system XAML wrapper
// only accepts SetBitmapAsync and cannot return the original bitmap.
namespace openterminal
{
    struct BitmapIcon :
        winrt::implements<BitmapIcon, winrt::Windows::UI::Xaml::Media::IImageSource,
                          ISoftwareBitmapNative>
    {
        explicit BitmapIcon(winrt::com_ptr<IWICBitmap> bitmap) :
            _bitmap{ std::move(bitmap) } {}

        HRESULT STDMETHODCALLTYPE GetData(REFIID iid, void** value) noexcept override
        {
            return _bitmap->QueryInterface(iid, value);
        }

    private:
        winrt::com_ptr<IWICBitmap> _bitmap;
    };

    inline winrt::Windows::UI::Xaml::Media::ImageSource BinaryIcon(
        std::wstring_view path, int index, int size)
    {
        wil::unique_hicon icon;
        if (FAILED(SHDefExtractIconW(std::wstring{ path }.c_str(), index, 0,
                                     &icon, nullptr, size)) || !icon)
        {
            return nullptr;
        }

        winrt::com_ptr<IWICImagingFactory> factory;
        winrt::com_ptr<IWICBitmap> bitmap;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(factory.put()))) ||
            FAILED(factory->CreateBitmapFromHICON(icon.get(), bitmap.put())))
        {
            return nullptr;
        }

        return winrt::make<BitmapIcon>(std::move(bitmap))
            .as<winrt::Windows::UI::Xaml::Media::ImageSource>();
    }
}
