#pragma once

#ifndef LZ_ISTREAM_LINES_HPP
#define LZ_ISTREAM_LINES_HPP

#include <Lz/detail/adaptors/istream_lines.hpp>

// clang-format off

LZ_MODULE_EXPORT namespace lz {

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
 */
LZ_INLINE_VAR constexpr detail::istream_lines_adaptor stream_lines{};


/**
 * @brief Type returned by lz::stream_lines. See its documentation for details.
 */
template<class CharT>
using istream_lines_iterable = detail::istream_lines_iterable<CharT>;

}

// clang-format on

#endif
