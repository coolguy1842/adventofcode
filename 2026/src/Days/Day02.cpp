#include <Days/Day02.hpp>
#include <Input/Day02.hpp>
#include <array>
#include <cstdint>
#include <spdlog/spdlog.h>

Day2::Waypoint Day2::charToWaypoint(const char& c) {
    switch(c) {
    case CHAR_WAYPOINT_RED:    return WAYPOINT_RED;
    case CHAR_WAYPOINT_ORANGE: return WAYPOINT_ORANGE;
    case CHAR_WAYPOINT_YELLOW: return WAYPOINT_YELLOW;
    case CHAR_WAYPOINT_GREEN:  return WAYPOINT_GREEN;
    case CHAR_WAYPOINT_BLUE:   return WAYPOINT_BLUE;
    case CHAR_WAYPOINT_VIOLET: return WAYPOINT_VIOLET;
    default:                   return WAYPOINT_END;
    }
}

uint8_t Day2::getDistance(const uint64_t& position, const char& c) { return getDistance(position, charToWaypoint(c)); }
uint8_t Day2::getDistance(const uint64_t& position, const Waypoint& waypoint) {
    const uint8_t clampedPosition = position % WAYPOINT_END;
    if(clampedPosition < waypoint) {
        return waypoint - clampedPosition;
    }

    return (WAYPOINT_END + waypoint) - clampedPosition;
}

void Day2::partA() {
    for(const char& c : input) {
        aSolution += getDistance(aSolution, c);
    }
}

void Day2::partB() {
    // use an array sized to fit any char to remove the need for char conversion
    std::array<uint64_t, 1 << 8> waypointCounts = {};
    for(const char& c : input) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
        waypointCounts[c]++;
    }

    bSolution = waypointCounts[CHAR_WAYPOINT_RED] * WAYPOINT_END;
    for(const char waypoint : { CHAR_WAYPOINT_VIOLET, CHAR_WAYPOINT_BLUE, CHAR_WAYPOINT_GREEN, CHAR_WAYPOINT_YELLOW, CHAR_WAYPOINT_ORANGE }) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-constant-array-index)
        bSolution += getDistance(bSolution, charToWaypoint(waypoint)) + ((waypointCounts[waypoint] - 1) * WAYPOINT_END);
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