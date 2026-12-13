add_module(mini.core 
    NO_MODULE_LOG 
    NO_MODULE_ENTRY
)

generate_api_header(mini.core PUBLIC PREFIX mini API assert)
generate_api_header(mini.core PUBLIC PREFIX mini API option)

if (NOT BUILD_SHARED_LIBS)
    set_property(GLOBAL APPEND PROPERTY STATIC_MODULE_ENTRY "mini.core")
    set_property(GLOBAL APPEND PROPERTY STATIC_INIT "__mini_core_start_module")
endif()

module_compile_definitions(mini.core 
    MODULE_OUTPUT_PREFIX="${CMAKE_SHARED_LIBRARY_PREFIX}"
    MODULE_OUTPUT_SUFFIX="${MODULE_OUTPUT_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX}"
)

target_sources(mini.core
PUBLIC
    FILE_SET type TYPE CXX_MODULES
    FILES
        type/type_config.cxx
        type/type_category.cxx
        type/type_operation.cxx
        type/type_convert.cxx
        type/type_common.cxx
        type/type_compare.cxx
        type/type_callable.cxx
        type/type_assign.cxx
        type/type_construct.cxx
        type/type_destruct.cxx
        type/type_object.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET utility TYPE CXX_MODULES
    FILES
        utility/forward.cxx
        utility/move.cxx
        utility/swap.cxx
        utility/exchange.cxx
        utility/declval.cxx
        utility/unreachable.cxx
        utility/ignore.cxx
        utility/initializer_list.cxx
        utility/source_location.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET memory TYPE CXX_MODULES
    FILES
        memory/allocator.cxx
        memory/deleter.cxx
        memory/cmemory.cxx
        memory/memory_operation.cxx
        memory/shared_counter.cxx
        memory/unique_ptr.cxx
        memory/shared_ptr.cxx
        memory/weak_ptr.cxx
        memory/ptr_view.cxx

PRIVATE
    memory/cstring.h
    memory/cwstring.h
    memory/memory.h
)

target_sources(mini.core
PUBLIC
    FILE_SET bit TYPE CXX_MODULES
    FILES
        $<${MSVC}:bit/bit_platform_msvc.cxx>
        bit/bit_base.cxx
        bit/bit_operation.cxx

PRIVATE
    bit/bit.h
)

target_sources(mini.core
PUBLIC
    FILE_SET math TYPE CXX_MODULES
    FILES
        math/math_base.cxx
        math/math_type.cxx
        math/math_operation.cxx

        math/numeric_limit.cxx
        math/ratio.cxx
        math/color.cxx
        math/rect.cxx
        math/rect_int.cxx
        math/vector2.cxx
        math/vector2_int.cxx
        math/vector3.cxx
        math/vector3_int.cxx
        math/vector4.cxx

PRIVATE
    math/cmath.h
)

target_sources(mini.core
PUBLIC
    FILE_SET iterator TYPE CXX_MODULES
    FILES
        iterator/iterator.cxx
        iterator/ptr_iterator.cxx
        iterator/move_iterator.cxx
        iterator/array_iterator.cxx
        iterator/circular_iterator.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET container TYPE CXX_MODULES
    FILES
        container/fixed_buffer.cxx
        container/dynamic_buffer.cxx
        container/trivial_buffer.cxx

        container/array.cxx
        container/array_view.cxx
        container/fixed_array.cxx
        container/fixed_queue.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET string TYPE CXX_MODULES
    FILES
        string/string_memory.cxx
        string/string_convert.cxx
        string/string_type.cxx
        string/string_view.cxx
        string/string.cxx
        string/format.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET debug TYPE CXX_MODULES
    FILES
        $<${WINDOWS}:debug/logger_win.cxx>
        $<${MACOS}:debug/logger_macos.cxx>
        debug/logger.cxx

        debug/assert_expr.cxx
        debug/assert_format.cxx
        debug/assert.cxx

PRIVATE
    $<${WINDOWS}:debug/impl/logger_win.cpp>
    $<${MACOS}:debug/impl/logger_macos.cpp>
    debug/impl/assert_format.cpp
    include/debug/assert.h
)

target_sources(mini.core
PUBLIC
    FILE_SET concurrency TYPE CXX_MODULES
    FILES
        $<${CLANG}:concurrency/atomic_platform_clang.cxx>
        $<${MSVC}:concurrency/atomic_platform_msvc.cxx>
        $<${WINDOWS}:concurrency/atomic_wait_win.cxx>
        $<${MACOS}:concurrency/atomic_wait_macos.cxx>
        concurrency/atomic_base.cxx
        concurrency/atomic_wait.cxx
        concurrency/atomic.cxx

        $<${WINDOWS}:concurrency/mutex_win.cxx>
        $<${MACOS}:concurrency/mutex_macos.cxx>
        concurrency/mutex.cxx

PRIVATE
    $<${WINDOWS}:concurrency/impl/atomic_win.cpp>
)

target_sources(mini.core
PUBLIC
    FILE_SET module TYPE CXX_MODULES
    FILES
        $<${WINDOWS}:module/module_win.cxx>
        $<${MACOS}:module/module_macos.cxx>
        module/module_system.cxx
        module/module_loader.cxx
        module/module_initializer.cxx

PRIVATE
    module/impl/module_system.cpp
)

target_sources(mini.core
PUBLIC
    FILE_SET algorithm TYPE CXX_MODULES
    FILES
        algorithm/algorithm_memory.cxx
        algorithm/algorithm.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET chrono TYPE CXX_MODULES
    FILES
        chrono/duration.cxx
        chrono/time_point.cxx
        $<${WINDOWS}:chrono/clock_win.cxx>
        $<${MACOS}:chrono/clock_macos.cxx>
        chrono/clock.cxx
)

target_sources(mini.core
PUBLIC
    FILE_SET core TYPE CXX_MODULES
    FILES
        core.cxx

PRIVATE
    include/config.h
    include/option.h
    $<${WINDOWS}:impl/win_include.h>
    impl/core.cpp
    impl/option.cpp
)

target_precompile_headers(mini.core 
PUBLIC
    include/config.h
    include/option.h
    include/debug/assert.h
)

target_include_directories(mini.core
PRIVATE
    impl/
)

target_link_libraries(mini.core 
PUBLIC
    convert_utf
    fmt::fmt-module
)

if (WINDOWS)
    target_link_libraries(mini.core PRIVATE synchronization.lib)
endif()
if (MSVC)
    target_compile_options(mini.core PRIVATE /wd4582)
endif()