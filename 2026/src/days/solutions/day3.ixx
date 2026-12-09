module;

#include <algorithm>
#include <iostream>
#include <ranges>
#include <string>
#include <tuple>
#include <vector>

export module days.solutions.day3;

import days.core;

using Position = std::tuple<int, int>;

std::vector<Position> tree_positions(std::istream& istream) {
    std::vector<Position> positions;
    int row = 0;
    std::string current_line;
    while (istream >> current_line) {
        // NB: Python-style enumerate(...) / C#'s Select((i, item) => ...) idea from this
        // StackOverflow post: https://stackoverflow.com/a/78761255/3145126
        for (const auto [legend, col] : std::views::zip(current_line, std::ranges::iota_view(0))) {
            if (legend == '#') {
                // This is a true--add its position.
                positions.emplace_back(std::make_tuple(row, col));
            }
        }

        ++row;
    }

    return positions;
}

std::string part1(std::istream& istream) {
    int squares = 0;
    auto trees = tree_positions(istream);

    // Loop through each tree, and see if it could make a proper square. A square is defined as
    // four trees all equidistant from each other, from the top-left, to the top-right, to the
    // bottom-right, to the bottom-left, and back to the top-left again.
    for (auto it = trees.begin(); it != trees.end(); ++it) {
        // Let the current tree (at *it) be the top-left.
        const auto [row, col] = *it;

        // Create an iterator that is at the start of the next row.
        auto next_row = it + 1;
        for (; next_row < trees.end(); ++next_row) {
            if (std::get<0>(*next_row) == row + 1) {
                break;
            }
        }

        // Look through each tree *after* this tree and see if we can make a square out of them,
        // assuming this tree was the top-right corner of the maybe-square. Note that if next_row
        // is the end row, then that means we're on the last row, and we can't make any more squares.
        if (next_row != trees.end()) {
            // Since the tree positions were read from the input file from left to right, the tree
            // positions *on this row* after this one will make the top-right corner of the potential
            // square(s).
            auto top_rights =
                std::views::filter(
                    std::ranges::subrange(it + 1, trees.end()),
                    [row] (const auto& pos) {
                        return std::get<0>(pos) == row;
                    });

            for (const auto top_right : top_rights) {
                // The row will be the same, so use the columns to figure out the length of the square's side.
                int side_length = std::get<1>(top_right) - col;

                // Now see if we can find the proper tree at the bottom left and bottom right position,
                // using the side length we calculated.
                auto bottom_left_row = row + side_length, bottom_left_col = col;
                auto bottom_left_it = std::find_if(
                    next_row,
                    trees.end(),
                    [bottom_left_row, bottom_left_col] (const auto& pos) {
                        return std::get<0>(pos) == bottom_left_row && std::get<1>(pos) == bottom_left_col;
                    });
                if (bottom_left_it == trees.end()) {
                    // Not a valid square because that position doesn't exist--move on.
                    continue;
                }

                auto bottom_right_row = row + side_length, bottom_right_col = col + side_length;
                auto bottom_right_it = std::find_if(
                    next_row,
                    trees.end(),
                    [bottom_right_row, bottom_right_col] (const auto& pos) {
                        return std::get<0>(pos) == bottom_right_row && std::get<1>(pos) == bottom_right_col;
                    });
                if (bottom_right_it == trees.end()) {
                    // Not a valid square--move on.
                    continue;
                }

                // If we have made it here, that means we have found a square!
                squares++;
            }
        }
    }

    return std::to_string(squares);
}

std::string part2(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

export namespace days::solutions {
    constexpr core::solution day3 = { .day = 3, .part1 = part1, .part2 = part2 };
}
