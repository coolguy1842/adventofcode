#ifndef __DAY_1_HPP__
#define __DAY_1_HPP__

#include <include/IDay.hpp>

class Day1 : public IDay {
private:
    struct Container {
        uint32_t id;
        size_t references;
    };

public:
    void partA() final;
    void partB() final;

    void printSolutions(std::bitset<2> parts = A | B) final;

private:
    static std::vector<std::shared_ptr<Container>> createContainers();

    uint32_t aSolution = 0;
    uint32_t bSolution = 0;
};

#endif