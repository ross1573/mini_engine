export module mini.core:module_initializer;

import :type.operation;
import :type.construct;
import :type.object;
import :string_view;
import :module_system;
import :module_loader;

namespace mini {

template <typename T>
concept InterfaceFactoryT =                                 //
    DerivedFromT<typename T::Interface, ModuleInterface> && //
    DefaultConstructibleT<typename T::Interface> &&         //
    NoThrowDefaultConstructibleT<T> &&                      //
    requires {
        { T{}.operator()() } -> SameAsT<ModuleInterface*>;
    };

export class StaticModuleInitializer {
public:
    template <InterfaceFactoryT T>
    static void registerUninitialized(StringView name)
    {
        moduleLoader.registerUninitialized(name, &T::operator());
    }

    static void registerUninitialized(StringView name, LoaderRef::Loader loader)
    {
        moduleLoader.registerUninitialized(name, loader);
    }
};

} // namespace mini