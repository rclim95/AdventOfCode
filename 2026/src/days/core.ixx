module;

#include <array>
#include <iostream>
#include <string>

export module days.core;

export namespace days::core {
    using SolutionFunc = std::string(*)(std::istream&);

    /**
     * Encapsulates an Advent of Code solution.
     */
    struct solution
    {
        /**
         * The day that this solution is for.
         */
        int day;

        /**
         * The function that will solve Part 1 for the current day.
         */
        SolutionFunc part1;

        /**
         * The function that will solve Part 2 for the current day.
         */
        SolutionFunc part2;
    };


    /**
     * Represents an exception that is thrown indicating a solution hasn't been implemented (yet).
     */
    class solution_not_implemented : public std::logic_error
    {
    public:
        /**
         * Constructor.
         */
        solution_not_implemented() : std::logic_error("Solution not yet implemented.") { }
    };
}