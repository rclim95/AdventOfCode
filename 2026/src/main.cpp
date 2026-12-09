#include <array>
#include <chrono>
#include <iostream>
#include <string>

#include <argparse/argparse.hpp>
#include <fmt/color.h>
#include <fmt/ostream.h>

import days.core;
import days.solutions.day1;
import days.solutions.day2;
import days.solutions.day3;

int main(int argc, char* argv[]) {
    constexpr auto solutions = std::to_array<days::core::solution>({
        days::solutions::day1,
        days::solutions::day2,
        days::solutions::day3,
    });

    argparse::ArgumentParser program("aoc2026");
    program.
            add_description(
                "Run the solution for an Advent of Code problem for the particular day and part, given a specific input file.");
    program.add_argument("--day")
           .help("Which day would you like to run?")
           .required()
           .scan<'d', int>()
           .metavar("DAY");
    program.add_argument("--part")
           .help("Which part would you like to run?")
           .required()
           .scan<'d', int>()
           .choices(1, 2)
           .metavar("PART");
    program.add_argument("input")
           .help("The input file to use.")
           .metavar("INPUT")
           .nargs(1)
           .required();

    try {
        program.parse_args(argc, argv);

        int day = program.get<int>("--day");
        int part = program.get<int>("--part");
        auto input_file = program.get<std::string>("input");

        // Find the solution that the user wants to run
        bool found_day = false;
        for (const auto& solution: solutions) {
            if (solution.day != day) {
                continue;
            }

            // We found it! Now determine which one we should run.
            days::core::SolutionFunc run_solution;
            switch (part) {
                case 1:
                    run_solution = solution.part1;
                    break;

                case 2:
                    run_solution = solution.part2;
                    break;

                default:
                    throw std::runtime_error(std::format("Unknown part \"{}\"", part));
            }

            found_day = true;
            std::fstream input_file_stream{ input_file };

            const auto start = std::chrono::high_resolution_clock::now();
            std::string answer = run_solution(input_file_stream);
            const auto end = std::chrono::high_resolution_clock::now();
            const auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

            fmt::print(
                fmt::fg(fmt::color::green) | fmt::emphasis::bold,
                "Answer: ");
            fmt::println(
                fmt::fg(fmt::color::green),
                "{}",
                answer);
            fmt::print(
                fmt::fg(fmt::color::cyan) | fmt::emphasis::bold,
                "Time:   ");
            fmt::println(
                fmt::fg(fmt::color::cyan),
                "{}",
                duration_ms);
            break;
        }

        if (!found_day) {
            fmt::println(
                fmt::fg(fmt::color::orange_red),
                "Error: Unable to find solution for day {}",
                day);
            return 2;
        }
    }
    catch (const days::core::solution_not_implemented&) {
        fmt::print(
            fmt::fg(fmt::color::orange),
            "Error: This particular problem is ");
        fmt::print(
            fmt::fg(fmt::color::orange) | fmt::emphasis::italic,
            "waiting");
        fmt::println(
            fmt::fg(fmt::color::orange),
            " to be implemented.");
    }
    catch (const std::exception& err) {
        fmt::println(
            fmt::fg(fmt::color::orange_red),
            "Error: {}",
            err.what());
        std::cout << program << std::endl;
        return 1;
    }

    return 0;
}
