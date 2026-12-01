#include <Days/Day01.hpp>
#include <Input/Day01.hpp>
#include <Util/StringUtil.hpp>
#include <algorithm>
#include <cstdio>
#include <memory>
#include <spdlog/spdlog.h>
#include <unordered_map>
#include <vector>

struct Container {
    uint32_t id;
    size_t references;
};

void Day1::partA() {
    std::vector<std::shared_ptr<Container>> containers;
    std::unordered_map<uint32_t, std::shared_ptr<Container>> containersByID;

    const char* text = input.c_str();
    while(true) {
        uint32_t id = 0;
        int read    = 0;

        if(sscanf(text, "%u%n", &id, &read) != 1) {
            break;
        }

        // add 1 to ignore new line
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        text += read + 1;

        auto it = containersByID.find(id);
        if(it != containersByID.end()) {
            it->second->references += 1;
            continue;
        }

        auto container = std::make_shared<Container>(Container{ .id = id, .references = 1 });

        containersByID[id] = container;
        containers.push_back(container);
    }

    std::ranges::sort(containers, [](const std::shared_ptr<Container>& a, const std::shared_ptr<Container>& b) { return a->references > b->references; });
    aSolution = containers[0]->id * containers[1]->id * containers[2]->id;
}

void Day1::partB() {
    std::vector<std::shared_ptr<Container>> containers;
    std::unordered_map<uint32_t, std::shared_ptr<Container>> containersByID;

    const char* text = input.c_str();
    while(true) {
        uint32_t id = 0;
        int read    = 0;

        if(sscanf(text, "%u%n", &id, &read) != 1) {
            break;
        }

        // add 1 to ignore new line
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        text += read + 1;

        auto it = containersByID.find(id);
        if(it != containersByID.end()) {
            it->second->references += 1;
            continue;
        }

        auto container = std::make_shared<Container>(Container{ .id = id, .references = 1 });

        containersByID[id] = container;
        containers.push_back(container);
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