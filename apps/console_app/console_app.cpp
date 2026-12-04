#include <print>

#include <core/buffer.h>

#include <mimalloc.h>

namespace
{
    struct constexpr_default_constructible
    {};

    struct runtime_default_constructible
    {
        runtime_default_constructible() noexcept
        {}
    };
}


int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) noexcept
{
    is_constexpr_default_constructible< constexpr_default_constructible >::value;

    static_assert(is_constexpr_default_constructible_v< constexpr_default_constructible >);
    static_assert(!is_constexpr_default_constructible_v< runtime_default_constructible >);

    double x = 0.1 + 0.2;
    D_ASSUME(x < x * x);
    
    return 0;
}