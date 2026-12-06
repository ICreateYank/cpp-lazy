#include <Lz/istream_lines.hpp>
#include <iostream>
#include <fstream>

int main() {
    /*
    file.txt contains:
    aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
    bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb

    ccccccccccccccccccccccccc

    */
    std::ifstream file(LZ_CURRENT_WORKING_DIR "/../tests/resources/file.txt");
    auto stream = lz::stream_lines(file); // stream contains a reference to `file`

    // After and during this for loop, `file` is altered!
    // This means that, for instance:
    // auto i1 = stream.begin();
    // auto i2 = stream.begin();
    // ++i1;
    // i2, which contains the stream by const reference, is also altered, meaning is contains the same buffer!
    for (const std::string& line : stream) {
        std::cout << line << ' ';
    }
    // prints:
    // "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    // "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
    // ""
    // "ccccccccccccccccccccccccc"
}
