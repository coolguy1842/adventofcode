#ifndef __DAY_1_HPP__
#define __DAY_1_HPP__

#include <include/IDay.hpp>

class Day1 : public IDay {
public:
    void partA() final;
    void partB() final;

    void printSolutions(std::bitset<2> parts = A | B) final;

private:
    uint32_t aSolution = 0;
    uint32_t bSolution = 0;
};

#endif