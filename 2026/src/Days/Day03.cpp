#include <Days/Day03.hpp>
#include <Input/Day03.hpp>
#include <Util/StringUtil.hpp>
#include <cstddef>
#include <cstdint>
#include <spdlog/spdlog.h>
#include <string>
#include <vector>

void Day3::partA() {
    size_t width = input.find_first_of('\n') + 1;
    if(width == std::string::npos) {
        aSolution = -1;
        return;
    }

    size_t i = -1;
    while((i = input.find('#', i + 1)) != std::string::npos) {
        // scan for boxes to the right
        for(size_t offset = 1; i + (offset + (offset * width)) < input.size() && input[i + offset] != '\n'; offset++) {
            const size_t yOffset = offset * width;

            // if there is a box to the right, bottom, and bottom right then square has been found
            if(
                input[i + offset] == '#' &&
                input[i + yOffset] == '#' &&
                input[i + offset + yOffset] == '#'
            ) {
                aSolution++;
            }
        }
    }
}

void Day3::partB() {
    std::vector<std::string> map = StringUtil::split(input, '\n');
    size_t width                 = input.find_first_of('\n') + 1;

    if(width == std::string::npos) {
        aSolution = -1;
        return;
    }

    size_t i = -1;
    while((i = input.find('#', i + 1)) != std::string::npos) {
        auto x = static_cast<int64_t>(i % width);
        auto y = static_cast<int64_t>(i / width);

        size_t j = -1;
        while((j = input.find('#', j + 1)) != std::string::npos) {
            if(j == i) {
                continue;
            }

            auto x2 = static_cast<int64_t>(j % width);
            auto y2 = static_cast<int64_t>(j / width);

            int64_t dX = x2 - x;
            int64_t dY = y2 - y;

            int64_t rightCornerX = x2 + dY;
            int64_t rightCornerY = y2 - dX;

            int64_t bottomCornerX = rightCornerX - dX;
            int64_t bottomCornerY = rightCornerY - dY;

            if(
                rightCornerX < 0 || rightCornerX >= map[0].size() ||
                rightCornerY < 0 || rightCornerY >= map.size() ||

                bottomCornerX < 0 || bottomCornerX >= map[0].size() ||
                bottomCornerY < 0 || bottomCornerY >= map.size() ||

                map[rightCornerY][rightCornerX] != '#' ||
                map[bottomCornerY][bottomCornerX] != '#'
            ) {
                continue;
            }

            bSolution++;
        }
    }
}

void Day3::printSolutions(std::bitset<2> parts) {
    if(parts.test(A)) {
        spdlog::info("Part A: {}", aSolution);
    }

    if(parts.test(B)) {
        spdlog::info("Part B: {}", bSolution / 4);
    }
}