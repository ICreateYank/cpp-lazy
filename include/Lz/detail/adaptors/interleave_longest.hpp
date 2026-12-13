#pragma once

#ifndef LZ_INTERLEAVE_LONGEST_ADAPTOR_HPP
#define LZ_INTERLEAVE_LONGEST_ADAPTOR_HPP

#include <Lz/detail/iterables/interleave_longest.hpp>
#include <Lz/detail/traits/remove_ref.hpp>

namespace lz {
namespace detail {

struct interleave_longest_adaptor {
    using adaptor = interleave_longest_adaptor;

    // TODO: docs
    template<class... Iterables>
    constexpr interleave_longest_iterable<remove_ref_t<Iterables>...> operator()(Iterables&&... iterables) const {
        return { std::forward<Iterables>(iterables)... };
    }
};

} // namespace detail
} // namespace lz

#endif // LZ_INTERLEAVE_LONGEST_ADAPTOR_HPP
