#ifndef __DAY_2_HPP__
#define __DAY_2_HPP__

#include <cstdint>
#include <include/IDay.hpp>

class Day2 : public IDay {
private:
    enum CharWaypoint : uint8_t {
        CHAR_WAYPOINT_RED    = 'r',
        CHAR_WAYPOINT_ORANGE = 'o',
        CHAR_WAYPOINT_YELLOW = 'y',
        CHAR_WAYPOINT_GREEN  = 'g',
        CHAR_WAYPOINT_BLUE   = 'b',
        CHAR_WAYPOINT_VIOLET = 'v'
    };

    enum Waypoint : uint8_t {
        WAYPOINT_RED = 0,
        WAYPOINT_ORANGE,
        WAYPOINT_YELLOW,
        WAYPOINT_GREEN,
        WAYPOINT_BLUE,
        WAYPOINT_VIOLET,
        WAYPOINT_END
    };

    static Waypoint charToWaypoint(const char& c);

    static uint8_t getDistance(const uint64_t& position, const Waypoint& waypoint);
    static uint8_t getDistance(const uint64_t& position, const char& c);

public:
    void partA() final;
    void partB() final;

    void printSolutions(std::bitset<2> parts = A | B) final;

private:
    uint64_t aSolution = 0;
    uint64_t bSolution = 0;
};

#endif