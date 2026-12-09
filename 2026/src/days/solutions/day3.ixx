module;

#include <iostream>
#include <string>

export module days.solutions.day3;

import days.core;

std::string part1(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

std::string part2(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

export namespace days::solutions {
    constexpr core::solution day3 = { .day = 3, .part1 = part1, .part2 = part2 };
}
