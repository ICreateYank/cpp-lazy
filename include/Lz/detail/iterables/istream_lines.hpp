#pragma once

#ifndef LZ_ISTREAM_LINES_ITERABLE_HPP
#define LZ_ISTREAM_LINES_ITERABLE_HPP

#include <Lz/detail/iterators/istream_lines.hpp>
#include <Lz/traits/lazy_view.hpp>
#include <Lz/util/default_sentinel.hpp>

namespace lz {
namespace detail {

template<class CharT>
class istream_lines_iterable : public lazy_view {
    using stream_type = std::basic_istream<CharT, std::char_traits<CharT>>;
    stream_type* _stream{ nullptr };

public:
    using iterator = istream_lines_iterator<CharT>;
    using const_iterator = iterator;
    using value_type = typename iterator::value_type;

    constexpr istream_lines_iterable() = default;

    constexpr explicit istream_lines_iterable(stream_type& stream) : _stream{ &stream } {
    }

    LZ_NODISCARD constexpr iterator begin() const {
        return iterator{ _stream };
    }

    LZ_NODISCARD constexpr default_sentinel_t end() const {
        return lz::default_sentinel;
    }

    const stream_type& get_stream() const {
        LZ_ASSERT(_stream != nullptr, "Uninitialized file");
        return *_stream;
    }

    stream_type& get_stream() {
        return const_cast<stream_type&>(static_cast<const istream_lines_iterable&>(*this).get_stream());
    }
};

} // namespace detail
} // namespace lz

#endif
