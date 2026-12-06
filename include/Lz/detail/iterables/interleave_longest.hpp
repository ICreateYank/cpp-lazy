#pragma once

#ifndef LZ_INTERLEAVE_LONGEST_ITERABLE_HPP
#define LZ_INTERLEAVE_LONGEST_ITERABLE_HPP

#include <Lz/detail/iterators/interleave_longest.hpp>
#include <Lz/detail/tuple_helpers.hpp>

namespace lz {
namespace detail {

template<class... Iterables>
class interleave_longest_iterable {
    std::tuple<maybe_owned<Iterables>...> _iterables{};

    template<size_t... I>
    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 size_t size(index_sequence<I...>) const {
        return max_variadic(static_cast<size_t>(lz::size(std::get<I>(_iterables)))...);
    }

    template<class Iterable2, size_t... Is>
    static interleave_longest_iterable<remove_ref_t<Iterable2>, Iterables...>
    concat_iterables(Iterable2&& iterable2, interleave_longest_iterable<Iterables...> zipper, index_sequence<Is...>) {
        return { std::forward<Iterable2>(iterable2), std::move(std::get<Is>(zipper._iterables))... };
    }

public:
    using iterator = interleave_longest_iterator<maybe_owned<Iterables>...>;
    using const_iterator = iterator;
    using value_type = typename iterator::value_type;

private:
    using seq = make_index_sequence<sizeof...(Iterables)>;
    using sentinel = typename iterator::sentinel;

    static constexpr bool return_sentinel =
        !is_bidi_tag<typename iterator::iterator_category>::value || disjunction<has_sentinel<Iterables>...>::value;

public:
#ifdef LZ_HAS_CONCEPTS

    constexpr interleave_longest_iterable()
        requires(std::default_initializable<maybe_owned<Iterables>> && ...)
    = default;

#else

    template<class I = decltype(_iterables), class = enable_if_t<std::is_default_constructible<I>::value>>
    constexpr interleave_longest_iterable() noexcept(std::is_nothrow_default_constructible<I>::value) {
    }

#endif

    template<class... Is>
    explicit LZ_CONSTEXPR_CXX_14 interleave_longest_iterable(Is&&... iterables) : _iterables{ std::forward<Is>(iterables)... } {
    }

#ifdef LZ_HAS_CONCEPTS

    [[nodiscard]] constexpr size_t size() const
        requires(sized<maybe_owned<Iterables>> && ...)
    {
        return size(seq{});
    }

#else

    template<bool S = conjunction<is_sized<Iterables>...>::value>
    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 enable_if_t<S, size_t> size() const {
        return size(seq{});
    }

#endif

#ifdef LZ_HAS_CXX_17

    [[nodiscard]] constexpr iterator begin() const {
        return { begin_tuple(_iterables), tuple_of<size_t>(seq{}) };
    }

    [[nodiscard]] constexpr auto end() const {
        if constexpr (!return_sentinel) {
            return iterator{ end_tuple(_iterables), iterables_size_tuple<size_t>(_iterables, seq{}) };
        }
        else {
            return typename iterator::sentinel{ end_tuple(_iterables) };
        }
    }

#else

    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 iterator begin() const {
        return { begin_tuple(_iterables) };
    }

    template<bool R = return_sentinel>
    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 enable_if_t<!R, iterator> end() const {
        return { smallest_end_tuple(_iterables, seq{}) };
    }

    template<bool R = return_sentinel>
    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 enable_if_t<R, typename iterator::sentinel> end() const {
        return sentinel{ end_tuple(_iterables) };
    }

#endif

    template<class Iterable>
    LZ_NODISCARD LZ_CONSTEXPR_CXX_14 friend interleave_longest_iterable<remove_ref_t<Iterable>, Iterables...>
    operator|(Iterable&& iterable, interleave_longest_iterable<Iterables...> zipper) {
        return concat_iterables(std::forward<Iterable>(iterable), std::move(zipper), seq{});
    }
};

} // namespace detail
} // namespace lz

#endif
