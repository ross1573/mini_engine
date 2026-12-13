export module mini.core:ignore;

namespace mini {

struct Ignore {
public:
    template <typename T>
    constexpr Ignore const& operator=(T const& /*unused*/) const noexcept
    {
        return *this;
    }
};

export CORE_API constexpr Ignore ignore;

}; // namespace mini