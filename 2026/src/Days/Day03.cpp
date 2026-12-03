#include <Days/Day03.hpp>
#include <Input/Day03.hpp>
#include <Util/StringUtil.hpp>
#include <spdlog/spdlog.h>

void Day3::partA() {
    const size_t width = input.find_first_of('\n') + 1;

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
    const auto width  = static_cast<int64_t>(input.find_first_of('\n') + 1);
    const auto height = static_cast<int64_t>(input.size()) / width;

    if(width == std::string::npos) {
        bSolution = -1;
        return;
    }

    size_t i = -1;
    while((i = input.find('#', i + 1)) != std::string::npos) {
        const auto x = static_cast<int64_t>(i % width);
        const auto y = static_cast<int64_t>(i / width);

        size_t j = i;
        // use last_of to search backwards from the current position, makes it only duplicate 1 instead of 3 times
        while((j = input.find_last_of('#', j - 1)) != std::string::npos) {
            const auto x2 = static_cast<int64_t>(j % width);
            const auto y2 = static_cast<int64_t>(j / width);

            const int64_t dX = x2 - x;
            const int64_t dY = y2 - y;

            const int64_t rightCornerX = x2 + dY;
            const int64_t rightCornerY = y2 - dX;

            const int64_t bottomCornerX = rightCornerX - dX;
            const int64_t bottomCornerY = rightCornerY - dY;

            if(
                rightCornerX < 0 || rightCornerX > width ||
                rightCornerY < 0 || rightCornerY > height ||

                bottomCornerX < 0 || bottomCornerX > width ||
                bottomCornerY < 0 || bottomCornerY > height ||

                input[rightCornerX + (rightCornerY * width)] != '#' ||
                input[bottomCornerX + (bottomCornerY * width)] != '#'
            ) {
                continue;
            }

            bSolution++;
        }
    }

    bSolution /= 2;
}

void Day3::printSolutions(std::bitset<2> parts) {
    if(parts.test(A)) {
        spdlog::info("Part A: {}", aSolution);
    }

    if(parts.test(B)) {
        spdlog::info("Part B: {}", bSolution);
    }
}