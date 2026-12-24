#pragma once

#include <memory>

#include <core/span.h>


template<class T>
[[nodiscard]] constexpr bool is_newmem(const T*const newmem, const T*const oldmem, const size_t size) noexcept
{
    if constexpr (std::is_void_v<T>)
    {
        return is_newmem
        (
            static_cast<const std::byte*const>(newmem),
            static_cast<const std::byte*const>(oldmem),
            size
        );
    }
    else
    {
        D_ASSERT(((nullptr != newmem) && (nullptr != oldmem)) || (0uz == size));
        return u_abs_distance(newmem, oldmem) >= size;
    }
}

template<class T>
[[nodiscard]] constexpr bool is_newmem(const T*const  newmem, const T*const oldmem, const T*const oldmem_end) noexcept
{
    return is_newmem(newmem, oldmem, u_distance(oldmem, oldmem_end));
}

template<class T, size_t Extent>
T* copynew(const span<const T, Extent> sp, T*const out) noexcept
{
    D_ASSERT(is_newmem(out, ::cdata(sp), std::size(sp)));
    return std::uninitialized_copy_n(::cdata(sp), std::size(sp), out);
}

template<class T, size_t Extent>
T* movenew(const span<T, Extent> sp, T*const out) noexcept
{
    D_ASSERT(is_newmem(out, ::cdata(sp), std::size(sp)));
    return std::uninitialized_move_n(std::data(sp), std::size(sp), out).second;
}

template<class T>
T* movenew(T*const first, T*const last, T*const out) noexcept
{
    D_ASSERT(is_newmem(out, first, last));
    return std::uninitialized_move(first, last, out);
}