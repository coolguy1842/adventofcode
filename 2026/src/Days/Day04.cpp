#include <Days/Day04.hpp>
#include <Input/Day04.hpp>
#include <Util/StringUtil.hpp>
#include <queue>
#include <set>
#include <spdlog/spdlog.h>

namespace {

struct QueueElement {
    std::string instructions;
    uint64_t matchScore;

    auto operator<=>(const QueueElement& b) const {
        return instructions.size() / matchScore <=> b.instructions.size() / matchScore;
    }
};

bool instructionsMatch(const std::string& barcode, const std::string& instructions) {
    for(size_t i = 0; i < barcode.size(); i++) {
        const char& instruction = instructions[i % instructions.size()];
        if(barcode[i] != instruction && barcode[i] != '?' && instruction != '?') {
            return false;
        }
    }

    return true;
}

uint64_t instructionsScore(const std::string& barcode, const std::string& instructions) {
    for(size_t i = 0; i < barcode.size(); i++) {
        const char& instruction = instructions[i % instructions.size()];
        if(barcode[i] != instruction && barcode[i] != '?') {
            return i;
        }
    }

    return barcode.size();
}

}; // namespace

void Day4::partA() {
    // this is pretty bad, my original solution which had to be scrapped because of runtime for part b
    // i cant really think of how to adapt the part b solution to work here, main issue is ? can be the first character, which then matches anything
    for(const std::string& barcode : StringUtil::split(input, '\n')) {
        std::optional<uint64_t> best;
        std::set<char> barcodeCharacters(barcode.begin(), barcode.end());

        auto it = barcodeCharacters.find('?');
        if(it != barcodeCharacters.end()) {
            barcodeCharacters.erase(it);

            if(barcodeCharacters.empty()) {
                best = 1;
            }
        }

        std::priority_queue<QueueElement, std::vector<QueueElement>, std::greater<>> queue;
        for(char color : barcodeCharacters) {
            const std::string instructions(1, color);
            uint64_t matchScore = instructionsScore(barcode, instructions);

            if(matchScore == barcode.size()) {
                best = 1;
                break;
            }

            if(matchScore > 0) {
                queue.push({ .instructions = instructions, .matchScore = matchScore });
            }
        }

        while(!queue.empty()) {
            const QueueElement element = queue.top();
            queue.pop();

            if(best.has_value() && element.instructions.size() > best) {
                continue;
            }

            std::string instructions = element.instructions;
            for(char color : barcodeCharacters) {
                const std::string nextInstructions = instructions + color;
                uint64_t matchScore                = instructionsScore(barcode, nextInstructions);

                if(matchScore == barcode.size() && (!best.has_value() || best.value() > nextInstructions.size())) {
                    best = nextInstructions.size();
                    if(best == 1) {
                        break;
                    }
                }

                if(nextInstructions.size() < barcode.size() && (!best.has_value() || nextInstructions.size() < best)) {
                    queue.push({ .instructions = nextInstructions, .matchScore = matchScore });
                }
            }
        }

        if(!best.has_value()) {
            spdlog::error("Couldn't find solution for: {}", barcode);
            return;
        }

        aSolution += best.value();
    }
}

void Day4::partB() {
    std::string barcode = input;
    std::erase(barcode, '\n');

    for(size_t i = 1; i <= barcode.size(); i++) {
        if(instructionsMatch(barcode, barcode.substr(0, i))) {
            bSolution = i;
            return;
        }
    }
}

void Day4::printSolutions(std::bitset<2> parts) {
    if(parts.test(A)) {
        spdlog::info("Part A: {}", aSolution);
    }

    if(parts.test(B)) {
        spdlog::info("Part B: {}", bSolution);
    }
}