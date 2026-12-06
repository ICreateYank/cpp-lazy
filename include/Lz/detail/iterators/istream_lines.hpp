#pragma once

#ifndef LZ_ISTREAM_LINES_ITERATOR_HPP
#define LZ_ISTREAM_LINES_ITERATOR_HPP

#include <Lz/detail/fake_ptr_proxy.hpp>
#include <Lz/detail/iterator.hpp>
#include <cstdio>
#include <iosfwd>
#include <string>

namespace lz {
namespace detail {

template<class>
class istream_lines_iterator;

template<class CharT>
class istream_lines_iterator
    : public iterator<istream_lines_iterator<CharT>, const std::basic_string<CharT, std::char_traits<CharT>>&,
                      fake_ptr_proxy<const std::basic_string<CharT, std::char_traits<CharT>>&>, std::ptrdiff_t,
                      std::input_iterator_tag, default_sentinel_t> {
    std::basic_istream<CharT, std::char_traits<CharT>>* _stream{ nullptr };
    std::string _buffer;

public:
    using value_type = std::basic_string<CharT, std::char_traits<CharT>>;
    using difference_type = std::ptrdiff_t;
    using reference = const value_type&;
    using pointer = fake_ptr_proxy<reference>;

    constexpr istream_lines_iterator() = default;

    explicit istream_lines_iterator(std::basic_istream<CharT, std::char_traits<CharT>>* stream) : _stream{ stream } {
        if (stream->peek() == EOF) {
            _stream = nullptr;
            return;
        }
        std::getline(*_stream, _buffer);
    }

    LZ_CONSTEXPR_CXX_14 istream_lines_iterator& operator=(default_sentinel_t) {
        _stream = nullptr;
        return *this;
    }

    LZ_CONSTEXPR_CXX_14 reference dereference() const {
        LZ_ASSERT_DEREFERENCABLE(!eq(lz::default_sentinel));
        return _buffer;
    }

    LZ_CONSTEXPR_CXX_14 reference dereference() {
        LZ_ASSERT_DEREFERENCABLE(!eq(lz::default_sentinel));
        return _buffer;
    }

    pointer arrow() const {
        return fake_ptr_proxy<decltype(**this)>(**this);
    }

    void increment() {
        LZ_ASSERT_INCREMENTABLE(!eq(lz::default_sentinel));
        if (!*_stream) {
            _stream = nullptr;
            return;
        }
        if (!std::getline(*_stream, _buffer)) {
            _stream = nullptr;
        }
    }

    LZ_CONSTEXPR_CXX_14 bool eq(const istream_lines_iterator& other) const {
        LZ_ASSERT_COMPATIBLE(_stream == other._stream || (_stream == nullptr && other._stream == nullptr));
        // We just verified both streams point to the same file, so tellg() will return the exact same amount. Therefore,
        // they're always equal.
        return true;
    }

    constexpr bool eq(default_sentinel_t) const {
        return _stream == nullptr;
    }
};

} // namespace detail
} // namespace lz

#endif
