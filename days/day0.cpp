#include <numeric>

#ifdef TESTING
#include <catch2/catch_test_macros.hpp>
#endif

#include "day0.h"

namespace aoc::day0 {

Day0::Day0(std::initializer_list<std::uint32_t> is) : is{is} {}

Day0 Day0::parse_day(std::ifstream &input) {
    Day0 day;

    for (std::uint32_t n; input >> n;)
        day.is.push_back(n);

    return day;
}

Day0::Part1Output Day0::part1() const {
    return std::accumulate(std::cbegin(is), std::cend(is), 0, [](std::uint32_t acc, std::uint32_t i) {
        return acc + i;
    });
}

Day0::Part2Output Day0::part2() const {
    return std::accumulate(std::cbegin(is), std::cend(is), 0, [](std::uint32_t acc, std::uint32_t i) {
        return acc * i;
    });
}

bool Day0::operator==(const Day0 &rhs) const {
    return is == rhs.is;
}

#ifdef TESTING
TEST_CASE("day 0", "[day0]") {
    const Day0 input{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    SECTION("parse_day") {
        std::ifstream input_fixture{"fixtures/day0-input.txt"};
        REQUIRE(input_fixture);

        const auto parsed_input{Day0::parse_day(input_fixture)};
        REQUIRE(parsed_input == input);
    }

    SECTION("part 1") {
        const auto expected = 55U, actual = input.part1();
        REQUIRE(expected == actual);
    }

    SECTION("part 2") {
        const auto expected = 0U, actual = input.part2();
        REQUIRE(expected == actual);
    }
}
#endif

} // namespace aoc::day0
