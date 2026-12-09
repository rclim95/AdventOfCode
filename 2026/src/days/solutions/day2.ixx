module;

#include <array>
#include <istream>
#include <map>
#include <string>

#include <fmt/printf.h>

export module days.solutions.day2;
import days.core;

constexpr std::array<std::tuple<char, int>, 6> waypoints = {
    std::make_tuple('r', 0),
    std::make_tuple('o', 1),
    std::make_tuple('y', 2),
    std::make_tuple('g', 3),
    std::make_tuple('b', 4),
    std::make_tuple('v', 5)
};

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
            else if (distance_traveled != 0 && std::get<0>(*current_waypoint) == next_waypoint) {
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
    // We can solve Part 2 keeping in mind of the following:
    // - We always start at the first waypoint "R".
    // - Because the waypoint pattern wraps around (there's only six unique waypoints--R, O, Y, G, B,
    //   and V), we should prefer going to waypoints that allows us to maximize this wrapping (e.g.,
    //   if we're on waypoint "R", the next waypoint we should go to is another "R" for a total of
    //   six waypoints traveled).
    // - However, if we can't maximize the wrapping trick (because we visited all repeated waypoints),
    //   we fall back to figuring out which letter would cause us to go further in distance, i.e.:
    //   - If we're on R, go to V (distance of 5), fallback to B (4), G (3), Y (2), or O (1) otherwise.
    //   - If we're on V, go to B (distance of 5), fallback to G (4), Y (3), O (2), or R (1) otherwise.
    //   - If we're on B, go to G (distance of 5). fallback to Y (4), O (3), R (2), or V (1) otherwise.
    //   - If we're on G, go to Y (distance of 5), fallback to O (4), R (3), V (2), or B (1) otherwise.
    //   - If we're on O, go to R (distance of 5), fallback to R (1), V (3), B (2), or Y (1) otherwise.
    //
    // So with that, create a frequency mapping of the number of time each colorful waypoint appears.
    std::map<char, int> waypoint_frequency;
    char next_waypoint = '\0';
    while (istream >> next_waypoint) {
        if (waypoint_frequency.contains(next_waypoint)) {
            waypoint_frequency[next_waypoint]++;
        }
        else {
            waypoint_frequency[next_waypoint] = 1;
        }
    }

    // Given the above, starting at R, the optimal visit order is "R", then "V", then "B", then "G",
    // then "Y", and then finally, "O". Use waypoint_frequency to calculate this optimal distance.
    constexpr std::array<char, 6> optimal_visit = { 'r', 'v', 'b', 'g', 'y', 'o' };
    char current_waypoint = 'r';
    int total_distance = 0;
    for (const auto& target_waypoint: optimal_visit) {
        if (waypoint_frequency.contains(target_waypoint)) {
            auto current_waypoint_it = std::ranges::find_if(waypoints, [current_waypoint](const auto& wp) {
                return std::get<0>(wp) == current_waypoint;
            });
            int distance_from_current = 0;

            // Move to that waypoint, calculating the total distance traveled, wrapping around
            // as needed.
            while (true) {
                if (current_waypoint_it == waypoints.end()) {
                    current_waypoint_it = waypoints.begin();
                }
                else if (distance_from_current != 0 && std::get<0>(*current_waypoint_it) == target_waypoint) {
                    // We're here! Stop.
                    break;
                }
                else {
                    distance_from_current++;
                    ++current_waypoint_it;
                }
            }

            // Our program does have this waypoint! Figure out the total distance traveled, keeping
            // in mind of wraparounds (hence the multiply by 6) and transitioning from one letter
            // to the next letter (hence the subtraction of 1, as that isn't a full repeat wraparound).
            const int frequency = waypoint_frequency[target_waypoint];
            total_distance += distance_from_current;
            total_distance += ((frequency - 1) * 6);
            current_waypoint = target_waypoint;
        }
    }

    return std::to_string(total_distance);
}

export namespace days::solutions {
    constexpr core::solution day2 = { .day = 2, .part1 = part1, .part2 = part2 };
}
