export module mini.core;

export import :type.config;
export import :type.category;
export import :type.match;
export import :type.transform;
export import :type.convert;
export import :type.common;
export import :type.compare;
export import :type.callable;
export import :type.assign;
export import :type.construct;
export import :type.destruct;
export import :type.object;

export import :ignore;
export import :initializer_list;
export import :source_location;
export import :declval;
export import :forward;
export import :move;
export import :swap;
export import :exchange;
export import :unreachable;

export import :assert;
export import :logger;

export import :allocator;
export import :deleter;
export import :cmemory;
export import :memory_operation;
export import :ptr_view;
export import :unique_ptr;
export import :shared_ptr;
export import :weak_ptr;

export import :bit_operation;

export import :math_type;
export import :math_operation;
export import :numeric_limit;
export import :ratio;
export import :color;
export import :rect;
export import :rect_int;
export import :vector2;
export import :vector2_int;
export import :vector3;
export import :vector3_int;
export import :vector4;

export import :iterator;
export import :ptr_iterator;
export import :move_iterator;
export import :array_iterator;
export import :circular_iterator;

export import :array;
export import :array_view;
export import :fixed_array;
export import :fixed_queue;

export import :string_memory;
export import :string_convert;
export import :string_type;
export import :string_view;
export import :string;
export import :format;

export import :atomic_base;
export import :atomic_platform;
export import :atomic_platform_wait;
export import :atomic;
export import :mutex;

export import :module_system;
export import :module_initializer;

export import :duration;
export import :time_point;
export import :clock;

export import :algorithm_memory;
export import :algorithm;

namespace mini {

export class CORE_API Core final : public ModuleInterface {
public:
    [[nodiscard]] size_t moduleCount() const noexcept { return moduleLoader.count(); } // NOLINT
};

} // namespace mini