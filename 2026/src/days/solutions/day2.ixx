module;

#include <array>
#include <istream>
#include <string>

#include <fmt/printf.h>

export module days.solutions.day2;
import days.core;

constexpr std::array<char, 6> waypoints = { 'r', 'o', 'y', 'g', 'b', 'v' };

std::string part1(std::istream& istream) {
    int total_distance = 0;
    auto current_waypoint = waypoints.begin();
    char next_waypoint = '\0';
    while (istream >> next_waypoint) {
        // waypoints represent the minimum repeated pattern of waypoints that the robot can
        // travel to. In other words, after the last waypoint 'v', the next waypoint is 'r', then
        // 'o', then 'y', etc.
        //
        // Move current_waypoint to the next waypoint we're supposed to go. If we reach the end,
        // then circle back.
        int distance_traveled = 0;
        while (true) {
            if (current_waypoint == waypoints.end()) {
                // We're at the end of the array--move back to the front.
                current_waypoint = waypoints.begin();
            }
            else if (distance_traveled != 0 && *current_waypoint == next_waypoint) {
                // Found our stop! Stop.
                break;
            }
            else {
                // Not the waypoint we're looking for--increase our distance.
                distance_traveled++;
                ++current_waypoint;
            }
        }

        // If we're here, that means we have found our waypoint. Add it to our distance traveled.
        total_distance += distance_traveled;
    }

    return std::to_string(total_distance);;
}

std::string part2(std::istream& istream) {
    throw days::core::solution_not_implemented();
}

export namespace days::solutions {
    export constexpr core::solution day2 = { .day = 2, .part1 = part1, .part2 = part2 };
}