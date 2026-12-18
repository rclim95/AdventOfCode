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
    int squares = 0;
    auto trees = tree_positions(istream);

    // Figure out the maximum width and height of trees
    const int max_col = std::ranges::max(trees |
        std::views::transform([] (const auto& t) { return std::get<0>(t); }));
    const int max_row = std::ranges::max(trees |
    std::views::transform([] (const auto& t) { return std::get<1>(t); }));

    for (auto it = trees.begin(); it != trees.end(); ++it) {
        const auto [current_row, current_col] = *it;
        const int max_left = current_col;
        const int max_right = max_col - current_col;

        // Now that we know the maximum left and maximum right distance, use that to calculate
        // what the second point that could represent a rotated square with the current tree
        // we're looking at.
        const auto is_relevant_point =
            [current_row, current_col, max_left, max_right](const auto& t) {
                const auto [other_row, other_col] = t;

                // Why do we do this? This is because max_left would give us the maximum height
                // that the square could be rotated, whereas max_right would give us the maximum
                // side length that the square could be rotated.
                return other_row >= current_row && other_col > current_col &&
                       other_row <= current_row + max_left && other_col <= current_col + max_right;
            };

        const auto& others = trees |
                std::views::filter(is_relevant_point) |
                std::ranges::to<std::vector>();
        for (const auto& [other_row, other_col] : others) {

            // Figure out the remaining points that would make up the square and check for their
            // existence.
            const int offset_x = other_col - current_col;
            const int offset_y = other_row - current_row;

            // Given the following rotated square:
            // ...A....         A = {current_row, current_col}
            // ......C.         C = {other_row, other_col}
            // .B......         D = {other_row + offset_x, other_col - offset_y}
            // ....D...         B = {current_row + offset_x, current_col - offset_x}
            //
            // We need to verify that B and D exists in our trees for us to consider it a square
            // position, given points A and C (which we already found).
            const std::array<Position, 2> points_to_check = {
                std::make_tuple(other_row + offset_x, other_col - offset_y),
                std::make_tuple(current_row + offset_x, current_col - offset_y)
            };
            bool found_all_tree = true;
            for (const auto& point : points_to_check) {
                if (const auto point_it = std::ranges::find(trees, point);
                    point_it == trees.end()) {
                    // One of the points we need is missing--break out.
                    found_all_tree = false;
                    break;
                }
            }

            if (found_all_tree) {
                // All points were found--add to our count.
                squares++;
            }
        }
    }

    return std::to_string(squares);
}

export namespace days::solutions {
    constexpr core::solution day3 = { .day = 3, .part1 = part1, .part2 = part2 };
}
