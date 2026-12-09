module;

#include <algorithm>
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <tuple>
#include <vector>

export module days.solutions.day1;
import days.core;

using ComparisonFunc = bool(*)(const int& first_frequency, const int& second_frequency);

int product_of_top_three_ids(std::istream& input, ComparisonFunc comparer) {
    std::map<int, int> frequency;

    // Go through each ID provided in our input file and
    int id = 0;
    while (input >> id) {
        if (frequency.contains((id))) {
            frequency[id]++;
        }
        else {
            frequency[id] = 1;
        }
    }

    // Sort the frequency from greatest to least.
    auto frequency_tuple = frequency |
            std::views::transform([](const auto& kv) {
                return std::make_tuple(kv.second, kv.first);
            });
    auto frequency_tuple_list = std::vector<std::tuple<int, int> >(
        std::ranges::begin(frequency_tuple),
        std::ranges::end(frequency_tuple));
    std::ranges::sort(
        frequency_tuple_list,
        [comparer](const auto& a, const auto& b) {
            const int first_frequency = std::get<0>(a);
            const int second_frequency = std::get<0>(b);
            return comparer(first_frequency, second_frequency);
        });

    // Look at the first three frequency, multiply them altogether, and return the result.
    int result = 1;
    for (int i = 0; i < 3; i++) {
        result *= std::get<1>(frequency_tuple_list[i]);
    }

    return result;
}

std::string part1(std::istream& input) {
    const int result = product_of_top_three_ids(
        input,
        [](const int& first, const int& second) {
            return first > second;
        });
    return std::to_string(result);
}

std::string part2(std::istream& input) {
    const int result = product_of_top_three_ids(
        input,
        [](const int& first, const int& second) {
            return first < second;
        });
    return std::to_string(result);
}

export namespace days::solutions {
    constexpr core::solution day1 = { .day = 1, .part1 = part1, .part2 = part2 };
}
