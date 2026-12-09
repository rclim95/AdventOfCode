module;

#include <iostream>
#include <string>

export module days.solutions.day${AOC_DAY};
import days.core;

std::string part1(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

std::string part2(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

export namespace days::solutions {
    constexpr core::solution day${AOC_DAY} = { .day = ${AOC_DAY}, .part1 = part1, .part2 = part2 };
}