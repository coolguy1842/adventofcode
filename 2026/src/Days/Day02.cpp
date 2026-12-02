#include <Days/Day02.hpp>
#include <Input/Day02.hpp>
#include <cstdint>
#include <spdlog/spdlog.h>
#include <vector>

Day2::Waypoint Day2::charToWaypoint(const char& c) {
    switch(c) {
    case 'r': return WAYPOINT_RED;
    case 'o': return WAYPOINT_ORANGE;
    case 'y': return WAYPOINT_YELLOW;
    case 'g': return WAYPOINT_GREEN;
    case 'b': return WAYPOINT_BLUE;
    case 'v': return WAYPOINT_VIOLET;
    default:  return WAYPOINT_END;
    }
}

uint8_t Day2::getDistance(const uint64_t& position, const char& c) { return getDistance(position, charToWaypoint(c)); }
uint8_t Day2::getDistance(const uint64_t& position, const Waypoint& waypoint) {
    const uint8_t clampedPosition = position % WAYPOINT_END;

    if(clampedPosition < waypoint) {
        return waypoint - clampedPosition;
    }

    return std::abs(static_cast<uint8_t>(WAYPOINT_END + waypoint) - clampedPosition);
}

void Day2::partA() {
    for(const char& c : input) {
        aSolution += getDistance(aSolution, c);
    }
}

void Day2::partB() {
    std::vector<Waypoint> waypoints;
    for(const char& c : input) {
        waypoints.push_back(charToWaypoint(c));
    }

    while(!waypoints.empty()) {
        const uint8_t clampedPosition = bSolution % WAYPOINT_END;

        auto best            = waypoints.begin();
        uint8_t bestDistance = getDistance(bSolution, *waypoints.begin());

        for(auto it = waypoints.begin(); it != waypoints.end(); it++) {
            // will always be best to go to the current waypoint so break early if it is
            if(*it == clampedPosition) {
                bestDistance = getDistance(bSolution, *it);
                best         = it;

                break;
            }

            const uint8_t distance = getDistance(bSolution, *it);
            if(bestDistance < distance) {
                bestDistance = distance;
                best         = it;
            }
        }

        waypoints.erase(best);
        bSolution += bestDistance;
    }
}

void Day2::printSolutions(std::bitset<2> parts) {
    if(parts.test(A)) {
        spdlog::info("Part A: {}", aSolution);
    }

    if(parts.test(B)) {
        spdlog::info("Part B: {}", bSolution);
    }
}