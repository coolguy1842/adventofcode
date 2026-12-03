#ifndef __DAY_3_HPP__
#define __DAY_3_HPP__

#include <include/IDay.hpp>

class Day3 : public IDay {
public:
    void partA() final;
    void partB() final;

    void printSolutions(std::bitset<2> parts = A | B) final;

private:
    uint64_t aSolution = 0;
    uint64_t bSolution = 0;
};

#endif