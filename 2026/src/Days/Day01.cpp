#include <Days/Day01.hpp>
#include <Input/Day01.hpp>
#include <Util/StringUtil.hpp>
#include <algorithm>
#include <cstdio>
#include <memory>
#include <spdlog/spdlog.h>
#include <unordered_map>
#include <vector>

std::vector<std::shared_ptr<Day1::Container>> Day1::createContainers() {
    std::vector<std::shared_ptr<Container>> containers;
    std::unordered_map<uint32_t, std::shared_ptr<Container>> containersByID;

    const char* text = input.c_str();

    uint32_t id = 0;
    int read    = 0;

    // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    while(sscanf((text += read), "%u\n%n", &id, &read) == 1) {
        auto it = containersByID.find(id);
        if(it != containersByID.end()) {
            it->second->references += 1;
            continue;
        }

        auto container = std::make_shared<Container>(Container{ .id = id, .references = 1 });

        containersByID[id] = container;
        containers.push_back(container);
    }

    return containers;
}

void Day1::partA() {
    auto containers = createContainers();
    // if less than 3 containers exist then show invalid number
    if(containers.size() < 3) {
        aSolution = -1;
        return;
    }

    std::ranges::sort(containers, [](const std::shared_ptr<Container>& a, const std::shared_ptr<Container>& b) { return a->references > b->references; });
    aSolution = containers[0]->id * containers[1]->id * containers[2]->id;
}

void Day1::partB() {
    auto containers = createContainers();
    // same as part a
    if(containers.size() < 3) {
        bSolution = -1;
        return;
    }

    std::ranges::sort(containers, [](const std::shared_ptr<Container>& a, const std::shared_ptr<Container>& b) { return a->references < b->references; });
    bSolution = containers[0]->id * containers[1]->id * containers[2]->id;
}

void Day1::printSolutions(std::bitset<2> parts) {
    if(parts.test(A)) {
        spdlog::info("Part A: {}", aSolution);
    }

    if(parts.test(B)) {
        spdlog::info("Part B: {}", bSolution);
    }
}