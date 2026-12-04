#ifndef __DAY_4_HPP__
#define __DAY_4_HPP__

#include <cstdint>
#include <include/IDay.hpp>

class Day4 : public IDay {
public:
    void partA() final;
    void partB() final;

    void printSolutions(std::bitset<2> parts = A | B) final;

private:
    uint64_t aSolution = 0;
    uint64_t bSolution = 0;
};

#endif