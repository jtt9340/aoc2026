#include <cstdlib>
#include <cstring>
#include <fstream>
#include <print>
#include <unistd.h>

#include "days/day0.h"

using aoc::day0::Day0;

constexpr auto Optstring = "hd:p:";
constexpr auto HelpMessage = R"([ -h ] | -d DAY [ -p PART ] INPUT_FILE

INPUT_FILE if a path to a file containing the puzzle input.

     -h      display this help message and exit
     -d DAY  which day  [0-25] to run
     -p PART which part [1-2] to run, leave unspecified for both parts)";

enum class Part {
    BothParts,
    Part1,
    Part2
};
using enum Part;

template <class... Args>
static void eprintln(std::format_string<Args...> fmt, Args&&... args) {
    std::println(stderr, fmt, std::forward<Args>(args)...);
}

static void usage(const char *progname, int exit_code) {
    eprintln("usage: {} {}", progname, HelpMessage);
    std::exit(exit_code);
}

template <class T>
concept IncompleteDay = requires(T day, std::ifstream &input) {
    { T::parse_day(input) } -> std::same_as<T>;
    { day.part1() } -> std::same_as<typename T::Part1Output>;
};

template <class T>
concept Day = IncompleteDay<T> and requires(T day) {
    { day.part2() } -> std::same_as<typename T::Part2Output>;
};

template <class T>
requires Day<T> or IncompleteDay<T>
static void run_part(const Part part, std::ifstream &input) {
    auto day = T::parse_day(input);
    if (part == BothParts || part == Part1)
        std::println("{}", day.part1());
    if (part == BothParts || part == Part2) {
        if constexpr (Day<T>)
            std::println("{}", day.part2());
        else
            eprintln("error: part not yet implemented");
    }
}

static int run_aoc(const long day, const Part part, std::ifstream &input) {
    int ret = EXIT_SUCCESS;

    switch (day) {
    case 0: run_part<Day0>(part, input); break;
    default:
            eprintln("error: day not yet implemented");
            ret = EXIT_FAILURE;
    }

    return ret;
}

int main(int argc, char **argv) {
    std::println("This is the Advent of Code 2026");

    int opt;
    char *str_end;
    auto day = -1L;
    auto part = BothParts;

    while ((opt = getopt(argc, argv, Optstring)) != -1) {
        switch (opt) {
        case 'd':
            day = std::strtol(optarg, &str_end, 10);
            if (optarg == str_end || day < 0 || day > 25) {
                eprintln("error: day must be a number in the range [0-25]");
                usage(argv[0], EXIT_FAILURE);
            }
            break;
        case 'p':
            if (std::strcmp(optarg, "1") == 0)
                part = Part1;
            if (std::strcmp(optarg, "2") == 0)
                part = Part2;
            else {
                eprintln("error: part must be a number in the range [1-2]");
                usage(argv[0], EXIT_FAILURE);
            }
            break;
        case 'h':
            usage(argv[0], EXIT_SUCCESS);  // fallthrough because this function never exits
        default: /* '?' */
            usage(argv[0], EXIT_FAILURE);
        }
    }

    if (day == -1) {
        eprintln("error: missing option -- 'd'");
        usage(argv[0], EXIT_FAILURE);
    }
    
    if (optind >= argc) {
        eprintln("error: missing path to puzzle input");
        usage(argv[0], EXIT_FAILURE);
    }

    const char *const input_path = argv[optind];
    std::ifstream input{input_path};
    if (!input) {
        eprintln("error: opening {} failed.", input_path);
        return EXIT_FAILURE;
    }

    return run_aoc(day, part, input);
}
