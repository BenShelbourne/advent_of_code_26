#include <fstream>
#include <regex>
#include <iostream>


// instruction
std::regex SEED{R"(Seed: ([a-zA-Z]+))"};
std::regex START(R"(Password start: ([0-9]+))");
std::regex LENGTH(R"(Password length: ([0-9]+))");

size_t getI(uint64_t target, const std::vector<std::pair<uint64_t, uint64_t>>& steps) {
    size_t idx;
    for(size_t i = 0; i < steps.size(); ++i) {
        if (steps.at(i).first > target) {
            idx = i - 1;
            break;
        }
    }
    return idx;
}

int main(int argc, char** argv) {
    std::ifstream file("resources/actual.txt");

    std::string seed;
    uint64_t start;
    uint64_t length;

    if (file.is_open()) {
        std::string line;
        while(getline(file, line)) {
            std::smatch matches;
            if (std::regex_search(line, matches, SEED)) {
                seed = matches[1];
            } else if (std::regex_search(line, matches, START)) {
                start = std::stoull(matches[1].str());
            } else if (std::regex_search(line, matches, LENGTH)) {
                length = std::stoull(matches[1].str());
            }
        }
    }

    size_t i = 0;

    uint64_t blockStart = seed.size();
    uint64_t blockLength = 1;
    std::vector<std::pair<uint64_t, uint64_t>> steps{ {blockStart, blockLength} };
    while(blockStart < start) {
        ++blockLength;
        ++i;
        blockStart = seed.size() + (i * (i + 1))/2;
        steps.push_back( {blockStart, blockLength} );
    }

    // p = 2i - offset = 2i - (target - blockStart)

    for (uint64_t p = start - 1; p < (start - 1 + length); ++p) {
        size_t i = getI(p, steps);
        uint64_t p1 = (2*i) - (p - steps.at(i).first);
        while(p1 >= seed.size()) {
            i = getI(p1, steps);
            p1 = (2*i) - (p1 - steps.at(i).first);
        }
        std::cout << seed[p1];
    }

    return 0;
}