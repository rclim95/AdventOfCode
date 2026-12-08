module;

#include <array>
#include <iostream>
#include <string>

export module days.core;

export namespace days::core {
    using SolutionFunc = std::string(*)(std::istream&);

    /// <summary>
    /// Encapsulates an Advent of Code solution.
    /// </summary>
    struct solution
    {
        /// <summary>
        /// The day that this solution is for.
        /// </summary>
        int day;

        /// <summary>
        /// The function that will solve Part 1 for the current day.
        /// </summary>
        SolutionFunc part1;

        /// <summary>
        /// The function that will solve Part 2 for the current day.
        /// </summary>
        SolutionFunc part2;
    };
}