#include <cstdint>
#include <fstream>
#include <vector>

#pragma once

namespace aoc::day0 {

class Day0 {
    std::vector<std::uint32_t> is;

public:
    using Part1Output = std::uint32_t;
    using Part2Output = std::uint32_t;

    Day0() = default;
    Day0(std::initializer_list<std::uint32_t> is);

    static Day0 parse_day(std::ifstream &input);

    Part1Output part1() const;
    Part2Output part2() const;

    bool operator==(const Day0 &rhs) const;
};

} // namespace aoc::day0
