#include <Lz/istream_lines.hpp>
#include <Lz/procs/chain.hpp>
#include <Lz/procs/to.hpp>
#include <cpp-lazy-ut-helper/pch.hpp>
#include <doctest/doctest.h>

TEST_CASE("With sentinels") {
    SUBCASE("Operator++, == and =, non moved") {
        std::ifstream file(CPP_LAZY_TESTS_DIR "/resources/file.txt");
        lz::istream_lines_iterable<char> streamer = lz::stream_lines(file);
        static_assert(!std::is_same<decltype(streamer.begin()), decltype(streamer.end())>::value, "Must be sentinel");

        std::vector<std::string> expected = { "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
                                              "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb", "",
                                              "ccccccccccccccccccccccccc" };
        REQUIRE(lz::equal(streamer, expected));

        file = std::ifstream(CPP_LAZY_TESTS_DIR "/resources/empty_file.txt");
        streamer = file | lz::stream_lines;
        expected = {};
        REQUIRE(lz::equal(streamer, expected));
        REQUIRE(&streamer.get_stream() == &file);
        REQUIRE(&static_cast<const lz::istream_lines_iterable<char>&>(streamer).get_stream() == &file);
    }
}

TEST_CASE("No sentinels") {
    std::ifstream file(CPP_LAZY_TESTS_DIR "/resources/file.txt");
    auto streamer = lz::stream_lines(file);

    SUBCASE("Operator==") {
        auto it = streamer.begin();
        auto it2 = streamer.begin();
        ++it;
        REQUIRE(it == it2); // always true for ==
    }
}

TEST_CASE("Empty and edge cases") {
    SUBCASE("Empty stream yields no lines") {
        std::istringstream ss("");
        auto lines = lz::stream_lines(ss);
        REQUIRE(lines.begin() == lz::default_sentinel);
    }

    SUBCASE("Single line without trailing newline") {
        std::istringstream ss("hello");
        auto lines = lz::stream_lines(ss);
        auto it = lines.begin();
        REQUIRE(it != lz::default_sentinel);
        REQUIRE(*it == "hello");
        ++it;
        REQUIRE(it == lz::default_sentinel);
    }

    SUBCASE("Trailing newline yields final empty line") {
        std::istringstream ss("hello\n");
        auto lines = lz::stream_lines(ss);
        auto it = lines.begin();
        REQUIRE(*it == "hello");
        ++it;
        REQUIRE(it == lz::default_sentinel);
    }

    SUBCASE("Consecutive empty lines in the middle") {
        std::istringstream ss("a\n\n\nb");
        std::vector<std::string> expected = { "a", "", "", "b" };
        REQUIRE(lz::equal(lz::stream_lines(ss), expected));
    }

    SUBCASE("Carriage returns are kept") {
        // Binary-mode Windows file: '\r' survives, only '\n' is stripped
        std::istringstream ss("a\r\nb\r\n");
        std::vector<std::string> expected = {
            "a\r",
            "b\r",
        };
        REQUIRE(lz::equal(lz::stream_lines(ss), expected));
    }
}

TEST_CASE("Reference invalidation") {
    SUBCASE("Previous reference is reused buffer") {
        std::istringstream ss("one\ntwo\nthree");
        auto lines = lz::stream_lines(ss);
        auto it = lines.begin();
        const std::string& first = *it;
        REQUIRE(first == "one");
        ++it;
        REQUIRE(&first == &*it); // same underlying buffer
        REQUIRE(first == "two"); // old reference now observes the new line
        ++it;
        REQUIRE(first == "three");
        ++it;
        REQUIRE(it == lz::default_sentinel);
    }
}

TEST_CASE("Borrowed stream") {
    SUBCASE("get_stream returns the borrowed stream") {
        std::istringstream ss("one\ntwo");
        auto lines = lz::stream_lines(ss);
        REQUIRE(&lines.get_stream() == &ss);

        const auto& clines = lines;
        REQUIRE(&clines.get_stream() == &ss);
    }

    SUBCASE("Stream can be rewound and re-iterated via get_stream") {
        std::istringstream ss("one\ntwo");
        auto lines = lz::stream_lines(ss);
        REQUIRE(lz::equal(lines, std::vector<std::string>{ "one", "two" }));

        lines.get_stream().clear();
        lines.get_stream().seekg(0);
        REQUIRE(lz::equal(lines, std::vector<std::string>{ "one", "two" }));
    }

    SUBCASE("Early exit leaves stream mid-way") {
        std::istringstream ss("one\ntwo\nthree");
        auto lines = lz::stream_lines(ss);
        auto it = lines.begin();
        ++it; // consumed "two"
        // Nothing else read so far: the third line is still in the stream
        std::string rest;
        std::getline(lines.get_stream(), rest);
        REQUIRE(rest == "three");
    }
}

TEST_CASE("Manual materialisation") {
    SUBCASE("Collecting copies is required") {
        std::istringstream ss("one\ntwo\nthree");
        auto lines = lz::stream_lines(ss);
        const auto collected = lines | lz::to<std::vector>();
        const auto expected = { "one", "two", "three" };
        REQUIRE(lz::equal(collected, expected));
    }
}
