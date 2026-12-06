#pragma once

#ifndef LZ_ISTREAM_LINES_ADAPTOR_HPP
#define LZ_ISTREAM_LINES_ADAPTOR_HPP

#include <Lz/detail/iterables/istream_lines.hpp>
#include <Lz/detail/traits/is_adaptor.hpp>
#include <Lz/procs/chain.hpp>


namespace lz {
namespace detail {

struct istream_lines_adaptor {
    /**
     * @brief Lazily splits a stream into lines.
     *
     * Creates an iterable that yields the lines of a stream, reading each line only when
     * the iterator is incremented. Lines are separated by `'\n'`; the newline itself is
     * stripped. Carriage returns (from Windows `\r\n` files) are *not* stripped. An empty
     * file yields no lines; a file ending in a newline yields a final empty line, mirroring
     * `std::getline` semantics.
     *
     * Two overloads:
     *  - **Lvalue** (`std::basic_istream&`): the iterable borrows the stream. The caller
     *    must keep the stream alive during iteration.
     *
     * @attention The iterator is an input iterator with a sentinel: a dereferenced line is
     * only valid until the next increment, since lines are read into a reused internal
     * buffer. Copy the yielded strings if you need to keep them. Exhaustion is detected
     * via `lz::default_sentinel`, not by dereferencing.
     *
     * @code{.cpp}
     * std::ifstream file("file.txt");
     * auto lines = lz::stream_lines(file);
     * for (const std::string& line : lines) {
     *     std::cout << line << '\n';
     * }
     *
     * // Pipes work too:
     * auto lines2 = file | lz::stream_lines;
     *
     * @endcode
     * @param input_stream The input stream by reference
     */
    template<class CharT>
    LZ_NODISCARD constexpr istream_lines_iterable<CharT>
    operator()(std::basic_istream<CharT, std::char_traits<CharT>>& input_stream) const {
        return istream_lines_iterable<CharT>{ input_stream };
    }
};

} // namespace detail
} // namespace lz

LZ_MODULE_EXPORT template<class CharT>
LZ_NODISCARD constexpr lz::detail::istream_lines_iterable<CharT>
operator|(std::basic_istream<CharT, std::char_traits<CharT>>& stream, lz::detail::istream_lines_adaptor adaptor) {
    return adaptor(stream);
}

#endif
