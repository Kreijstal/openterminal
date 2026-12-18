#pragma once

// ABI from the Microsoft.UI.Xaml 2.8.4 WinMD pinned in phase2/upstreams.json.
// The packaged WinUI controls have no Windows SDK headers.
namespace openxaml::winrt {

struct TabDragStartingArgs : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Cancel(boolean*) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Cancel(boolean) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Data(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Item(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Tab(IInspectable**) = 0;
};

struct TabDragCompletedArgs : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_DropResult(INT32*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Item(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Tab(IInspectable**) = 0;
};

class TabDragEvent final : public ComObject, public TabDragStartingArgs, public TabDragCompletedArgs {
public:
    explicit TabDragEvent(IInspectable* tab, bool completed = false)
        : tab_(tab), completed_(completed) { tab_->AddRef(); }
    ~TabDragEvent() override {
        if (data_) data_->Release();
        tab_->Release();
    }
    const wchar_t* RuntimeClassName() const override {
        return completed_ ? L"Microsoft.UI.Xaml.Controls.TabViewTabDragCompletedEventArgs"
                          : L"Microsoft.UI.Xaml.Controls.TabViewTabDragStartingEventArgs";
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        constexpr GUID starting = {0x97682812, 0x1a7b, 0x53fd,
            {0x8b, 0x4e, 0xc2, 0xf7, 0x0d, 0x2a, 0xd2, 0x50}};
        constexpr GUID completed = {0x791fc623, 0xc8f6, 0x5102,
            {0x81, 0xbd, 0x18, 0x69, 0xcd, 0xe8, 0x22, 0x84}};
        if (completed_) {
            OPENXAML_QI_ARM(completed, TabDragCompletedArgs)
            OPENXAML_QI_ARM(IID_IUnknown, TabDragCompletedArgs)
            OPENXAML_QI_ARM(::openxaml::iid::IInspectable, TabDragCompletedArgs)
        } else {
            OPENXAML_QI_ARM(starting, TabDragStartingArgs)
            OPENXAML_QI_ARM(IID_IUnknown, TabDragStartingArgs)
            OPENXAML_QI_ARM(::openxaml::iid::IInspectable, TabDragStartingArgs)
        }
        *object = nullptr;
        return E_NOINTERFACE;
    }
    OPENXAML_COM_BOILERPLATE()
    HRESULT STDMETHODCALLTYPE get_Cancel(boolean* value) override {
        if (!value) return E_POINTER;
        *value = cancelled;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE put_Cancel(boolean value) override {
        cancelled = value;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Data(IInspectable** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (!data_) {
            constexpr GUID data_package = {0x61ebf5c7, 0xefea, 0x4346,
                {0x95, 0x54, 0x98, 0x1d, 0x7e, 0x19, 0x8f, 0xfe}};
            constexpr wchar_t name[] = L"Windows.ApplicationModel.DataTransfer.DataPackage";
            HSTRING key = nullptr;
            HRESULT hr = WindowsCreateString(name, ARRAYSIZE(name) - 1, &key);
            IInspectable* instance = nullptr;
            if (SUCCEEDED(hr)) hr = RoActivateInstance(key, &instance);
            WindowsDeleteString(key);
            if (FAILED(hr)) return hr;
            hr = instance->QueryInterface(data_package, reinterpret_cast<void**>(&data_));
            instance->Release();
            if (FAILED(hr)) return hr;
        }
        *value = data_;
        data_->AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Tab(IInspectable** value) override {
        if (!value) return E_POINTER;
        *value = tab_;
        tab_->AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Item(IInspectable** value) override { return get_Tab(value); }
    HRESULT STDMETHODCALLTYPE get_DropResult(INT32* value) override {
        if (!value) return E_POINTER;
        *value = moved ? 2 : 0; // DataPackageOperation.Move or None
        return S_OK;
    }

    boolean cancelled = 0;
    bool moved = false;
private:
    IInspectable* tab_;
    IInspectable* data_ = nullptr;
    bool completed_;
};

class TabCollectionChange final : public ComObject,
                                  public ABI::Windows::Foundation::Collections::IVectorChangedEventArgs {
    using Args = ABI::Windows::Foundation::Collections::IVectorChangedEventArgs;
    using Change = ABI::Windows::Foundation::Collections::CollectionChange;
public:
    TabCollectionChange(Change kind, UINT32 index) : kind_(kind), index_(index) {}
    const wchar_t* RuntimeClassName() const override {
        return L"Windows.Foundation.Collections.VectorChangedEventArgs";
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (!object) return E_POINTER;
        constexpr GUID changed = {0x575933df, 0x34fe, 0x4480,
            {0xaf, 0x15, 0x07, 0x69, 0x1f, 0x3d, 0x5d, 0x9b}};
        OPENXAML_QI_ARM(changed, Args)
        OPENXAML_QI_ARM(IID_IUnknown, Args)
        OPENXAML_QI_ARM(::openxaml::iid::IInspectable, Args)
        *object = nullptr;
        return E_NOINTERFACE;
    }
    OPENXAML_COM_BOILERPLATE()
    HRESULT STDMETHODCALLTYPE get_CollectionChange(Change* value) override {
        if (!value) return E_POINTER;
        *value = kind_;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Index(UINT32* value) override {
        if (!value) return E_POINTER;
        *value = index_;
        return S_OK;
    }
private:
    Change kind_;
    UINT32 index_;
};

// The three typed delegates have the same COM calling convention.
struct TabHandler {
    struct Vtable {
        HRESULT (STDMETHODCALLTYPE* QueryInterface)(TabHandler*, REFIID, void**);
        ULONG (STDMETHODCALLTYPE* AddRef)(TabHandler*);
        ULONG (STDMETHODCALLTYPE* Release)(TabHandler*);
        HRESULT (STDMETHODCALLTYPE* Invoke)(TabHandler*, IInspectable*, IInspectable*);
    };
    const Vtable* abi;
    void AddRef() { abi->AddRef(this); }
    void Release() { abi->Release(this); }
};

class TabHandlers : public std::map<LONGLONG, TabHandler*> {
public:
    TabHandlers() = default;
    TabHandlers(const TabHandlers& other) : std::map<LONGLONG, TabHandler*>(other) {
        for (auto& pair : *this) pair.second->AddRef();
    }
    TabHandlers& operator=(const TabHandlers&) = delete;
    ~TabHandlers() { for (auto& pair : *this) pair.second->Release(); }
    void Raise(IInspectable* sender, IInspectable* args) {
        auto snapshot = *this;
        for (auto& pair : snapshot) {
            auto* handler = pair.second;
            if (FAILED(handler->abi->Invoke(handler, sender, args)))
                TraceRuntime("OpenXaml: tab drag handler failed\n");
        }
    }
};

}  // namespace openxaml::winrt
