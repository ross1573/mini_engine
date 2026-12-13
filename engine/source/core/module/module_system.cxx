export module mini.core:module_system;

import :type.config;
import :type.category;
import :type.convert;
import :assert;
import :memory_operation;
import :array;
import :format;
import :string;
import :string_view;
import :deleter;
import :unique_ptr;
import :shared_ptr;
import :module_platform;

namespace mini {

export class CORE_API ModuleInterface {
private:
    friend class ModuleLoader;

public:
    ModuleInterface() noexcept = default;
    virtual ~ModuleInterface() noexcept = default;

public:
    ModuleInterface(ModuleInterface const&) = delete;
    ModuleInterface(ModuleInterface&&) = delete;

    ModuleInterface& operator=(ModuleInterface const&) = delete;
    ModuleInterface& operator=(ModuleInterface&&) = delete;
};

struct CORE_API ModulePoilcy {
public:
    typedef void (*CallbackFunc)();
    typedef bool (*ValidFunc)(NativeModuleHandle);
    typedef void (*DeleteFunc)(NativeModuleHandle);

    ValidFunc validator;
    DeleteFunc deleter;
};

class CORE_API ModuleHandle {
public:
    typedef NativeModuleHandle NativeModule;
    typedef ModulePoilcy::CallbackFunc CallbackFunc;
    typedef ModulePoilcy::ValidFunc ValidFunc;
    typedef ModulePoilcy::DeleteFunc DeleteFunc;

protected:
    ModulePoilcy const* m_policy;
    NativeModule m_nativeModule;
    UniquePtr<ModuleInterface> m_interface;
    String m_libraryName;
    Array<CallbackFunc> m_exitCallback;

public:
    ModuleHandle(ModulePoilcy const*, NativeModule, ModuleInterface*, StringView) noexcept;
    ModuleHandle(ModuleHandle&&) noexcept = default;
    ~ModuleHandle() noexcept;

    [[nodiscard]] bool valid() const noexcept;

    bool atExit(CallbackFunc) noexcept;
    bool removeAtExit(CallbackFunc) noexcept;

    [[nodiscard]] String libraryName() const noexcept { return m_libraryName; }
    [[nodiscard]] NativeModule nativeHandle() noexcept { return m_nativeModule; }
    [[nodiscard]] ModuleInterface* interface() const noexcept { return m_interface.get(); }

    ModuleHandle& operator=(ModuleHandle&&) noexcept = default;

    static SharedPtr<ModuleHandle> load(StringView);
};

class CORE_API DynamicModuleHandle : public ModuleHandle {
public:
    typedef ModuleHandle::NativeModule NativeModule;
    typedef ModuleInterface* (*StartFunc)();

    static constexpr ModulePoilcy policy = ModulePoilcy{
        .validator = [](NativeModule nativeModule) { return nativeModule != nullptr; },
        .deleter = unloadModule,
    };

public:
    DynamicModuleHandle(StringView name) noexcept;

    template <typename RetT, typename... Args, typename FuncT = RetT (*)(Args...)>
    FuncT function(StringView name)
    {
        ENSURE(m_nativeModule, "module not loaded") {
            return nullptr;
        }

        void* funcPtr = loadFunction(m_nativeModule, name);
        return reinterpret_cast<FuncT>(funcPtr);
    }
};

class CORE_API StaticModuleHandle : public ModuleHandle {
public:
    typedef ModuleHandle::NativeModule NativeModule;

    inline static NativeModule programHandle = loadMainProgram();
    static constexpr ModulePoilcy policy = ModulePoilcy{.validator = nullptr, .deleter = nullptr};

public:
    StaticModuleHandle(StringView name, ModuleInterface* interface) noexcept
        : ModuleHandle(&policy, programHandle, interface, name)
    {
    }
};

template <typename T>
concept ModuleInterfaceT = //
    ValueT<T> &&           //
    ConvertibleToT<T const volatile*, ModuleInterface const volatile*>;

template <typename From, typename To>
concept RelatedInterfaceToT = //
    ModuleInterfaceT<From> && //
    ModuleInterfaceT<To> &&   //
    ExplicitlyConvertibleToT<From const volatile*, To const volatile*>;

export template <ModuleInterfaceT T>
class Module {
private:
    typedef ModuleHandle Handle;

    template <ModuleInterfaceT U>
    friend class Module;

public:
    typedef Handle::NativeModule NativeModule;
    typedef Handle::CallbackFunc CallbackFunc;
    typedef T Interface;
    typedef T& InterfaceReference;
    typedef T* InterfacePointer;

private:
    SharedPtr<Handle> m_handle;
    InterfacePointer m_interface;

public:
    Module() noexcept;
    ~Module() noexcept;
    Module(Module const&) noexcept = default;
    Module(Module&&) noexcept = default;

    explicit Module(StringView name);
    template <UnboundAllocatorT AllocT>
    Module(StringView name, AllocT const& alloc);
    template <RelatedInterfaceToT<T> U>
    Module(Module<U> const& other) noexcept;
    template <RelatedInterfaceToT<T> U>
    Module(Module<U>&& other) noexcept;

    template <UnboundAllocatorT AllocT>
    void load(StringView name, AllocT const& alloc);
    void load(StringView name);
    void release() noexcept;

    bool atExit(CallbackFunc func) noexcept;
    bool removeAtExit(CallbackFunc func) noexcept;

    [[nodiscard]] bool valid() const noexcept;
    [[nodiscard]] String libraryName() const noexcept;
    [[nodiscard]] InterfacePointer interface() const noexcept;
    [[nodiscard]] NativeModule nativeHandle() const noexcept;

    template <RelatedInterfaceToT<T> U>
    [[nodiscard]] bool equals(Module<U> const& other) const noexcept;
    template <RelatedInterfaceToT<T> U>
    [[nodiscard]] bool handleEquals(Module<U> const& other) const noexcept;

    InterfaceReference operator*() const noexcept;
    InterfacePointer operator->() const noexcept;

    Module& operator=(Module const&) noexcept = default;
    Module& operator=(Module&&) noexcept = default;

    template <RelatedInterfaceToT<T> U>
    Module& operator=(Module<U> const& other) noexcept;
    template <RelatedInterfaceToT<T> U>
    Module& operator=(Module<U>&& other) noexcept;

private:
    Interface* queryInterface() const noexcept;
};

template <ModuleInterfaceT T>
inline Module<T>::Module() noexcept
    : m_interface(nullptr)
{
}

template <ModuleInterfaceT T>
inline Module<T>::Module(StringView name)
{
    m_handle = Handle::load(name);
    ENSURE(m_handle, "failed to load module {}", name) {
        return;
    }

    m_interface = queryInterface();
    ENSURE(m_interface, "interface not found for {}", name) {
        m_handle.reset();
        return;
    }
}

template <ModuleInterfaceT T>
inline Module<T>::~Module() noexcept
{
    m_interface = nullptr;
}

template <ModuleInterfaceT T>
template <UnboundAllocatorT AllocT>
inline Module<T>::Module(StringView name, AllocT const& alloc)
    : m_handle(Handle::load(name), alloc)
    , m_interface(queryInterface())
{
    if (m_interface == nullptr) [[unlikely]] {
        m_handle.reset();
    }
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
inline Module<T>::Module(Module<U> const& other) noexcept
    : m_handle(other.m_handle)
    , m_interface(static_cast<U*>(other.m_interface))
{
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
inline Module<T>::Module(Module<U>&& other) noexcept
    : m_handle(moveCast(other.m_handle))
{
    m_interface = static_cast<U*>(other.m_interface);
    other.m_interface = nullptr;
}

template <ModuleInterfaceT T>
inline bool Module<T>::valid() const noexcept
{
    return m_handle.valid();
}

template <ModuleInterfaceT T>
template <UnboundAllocatorT AllocT>
inline void Module<T>::load(StringView name, AllocT const& alloc)
{
    m_handle.reset(Handle::load(name), DefaultDeleter<Handle>{}, alloc);
    m_interface = queryInterface();

    if (m_interface == nullptr) [[unlikely]] {
        m_handle.reset();
    }
}

template <ModuleInterfaceT T>
inline void Module<T>::load(StringView name)
{
    m_handle = Handle::load(name);
    m_interface = queryInterface();

    if (m_interface == nullptr) [[unlikely]] {
        m_handle.reset();
    }
}

template <ModuleInterfaceT T>
inline void Module<T>::release() noexcept
{
    m_handle.reset();
    m_interface = nullptr;
}

template <ModuleInterfaceT T>
inline bool Module<T>::atExit(CallbackFunc func) noexcept
{
    return m_handle.valid() ? m_handle->atExit(func) : false;
}

template <ModuleInterfaceT T>
inline bool Module<T>::removeAtExit(CallbackFunc func) noexcept
{
    return m_handle.valid() ? m_handle->removeAtExit(func) : false;
}

template <ModuleInterfaceT T>
inline String Module<T>::libraryName() const noexcept
{
    return m_handle.valid() ? m_handle->libraryName() : String();
}

template <ModuleInterfaceT T>
inline Module<T>::InterfacePointer Module<T>::interface() const noexcept
{
    return m_interface;
}

template <ModuleInterfaceT T>
inline Module<T>::NativeModule Module<T>::nativeHandle() const noexcept
{
    return m_handle != nullptr ? m_handle->nativeHandle() : nullptr;
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
bool Module<T>::equals(Module<U> const& other) const noexcept
{
    return m_handle.ownerEquals(other) && m_interface == other.m_interface;
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
bool Module<T>::handleEquals(Module<U> const& other) const noexcept
{
    return m_handle.ownerEquals(other);
}

template <ModuleInterfaceT T>
inline Module<T>::InterfaceReference Module<T>::operator*() const noexcept
{
    ASSERT(m_interface, "null dereference of module {}", libraryName());
    return *m_interface;
}

template <ModuleInterfaceT T>
inline Module<T>::InterfacePointer Module<T>::operator->() const noexcept
{
    ASSERT(m_interface, "null dereference of module {}", libraryName());
    return m_interface;
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
inline Module<T>& Module<T>::operator=(Module<U> const& other) noexcept
{
    m_handle = other.m_handle;
    m_interface = static_cast<T>(other.m_interface);
}

template <ModuleInterfaceT T>
template <RelatedInterfaceToT<T> U>
inline Module<T>& Module<T>::operator=(Module<U>&& other) noexcept
{
    m_handle = moveCast(other.m_handle);
    m_interface = static_cast<T>(other.m_interface);
    other.m_interface = nullptr;
}

template <ModuleInterfaceT T>
inline Module<T>::Interface* Module<T>::queryInterface() const noexcept
{
    if (!m_handle.valid()) [[unlikely]] {
        return nullptr;
    }

    return dynamic_cast<Interface*>(m_handle->interface());
}

template <ModuleInterfaceT T, ModuleInterfaceT U>
inline bool operator==(Module<T> const& lhs, Module<U> const& rhs) noexcept
{
    return lhs.equals(rhs);
}

} // namespace mini