#include "../common/utils.cpp"
#include <regex>
#include <iostream>

using Instructions = std::vector<std::string>;
using CoOrdinates = std::pair<int, int>;

// ([a-zA-Z]+) is between ([a-zA-Z]+) and ([a-zA-Z]+)
std::regex IS_BETWEEN{R"(([a-zA-Z]+) is between ([a-zA-Z]+) and ([a-zA-Z]+))"};
// ([a-zA-Z]+) is at (([0-9]+),([0-9]+))
std::regex IS_AT{R"(([a-zA-Z]+) is at (([0-9]+),([0-9]+)))"};
// ([a-zA-Z]+) is (([-|+]?[0-9]+),([-|+]?[0-9]+)) from ([a-zA-Z]+)
std::regex IS_FROM{R"(([a-zA-Z]+) is (([-|+]?[0-9]+),([-|+]?[0-9]+)) from ([a-zA-Z]+))"};
// instruction
std::regex INSTRUCTION{R"(^([a-zA-Z]+))"};

int applyDiff(int from, std::string to) {
    if(to.front() == '+') {
        to.erase(0,1);
        return from + std::atoi(to.c_str());
    } else if (to.front() == '-') {
        to.erase(0,1);
        return from - std::atoi(to.c_str());
    }
}

CoOrdinates findCoOrds(const std::string& target, Instructions& instructions) {
    for(std::string instruction : instructions) {
        std::smatch matches;
        std::regex_search(instruction, matches, INSTRUCTION);
        if(matches[0] == target) {
            std::smatch matches;
            if(std::regex_search(instruction, matches, IS_AT)) {
                std::string x = matches[3];
                std::string y = matches[4];
                return {std::atoi(x.c_str()), std::atoi(y.c_str())};
            } else if (std::regex_search(instruction, matches, IS_BETWEEN)) {
                CoOrdinates firstHalf = findCoOrds(matches[2], instructions);
                CoOrdinates secondHalf = findCoOrds(matches[3], instructions);
                return {((firstHalf.first+secondHalf.first)/2), ((firstHalf.second+secondHalf.second)/2)};
            } else if (std::regex_search(instruction, matches, IS_FROM)) {
                CoOrdinates from = findCoOrds(matches[5], instructions);
                std::string x = matches[3];
                std::string y = matches[4];
                return {applyDiff(from.first, x), applyDiff(from.second, y)};
            }
        }
    }
}

int main(int argc, char** argv) {
    // find SHOVEL and recurse both parts 
    // x1 + x2/2, y1 + y2/2
    Instructions instructions = readFileToStringVector("resources/actual.txt");
    std::string firstSearch;
    std::string secondSearch;
    for(std::string instruction : instructions) {
        std::smatch matches;
        if(std::regex_search(instruction, matches, IS_BETWEEN)) {
            if(matches[1] == "SHOVEL") {
                firstSearch = matches[2];
                secondSearch = matches[3];
            }
        }
    }

    std::cout << "SHOVEL is between " << firstSearch << " and " << secondSearch << "\n";
    CoOrdinates from = findCoOrds(firstSearch, instructions);
    CoOrdinates to = findCoOrds(secondSearch, instructions);
    int x = (from.first + to.first) / 2;
    int y = (from.second + to.second) / 2;

    std::cout << "Part1: (" << x << "," << y  << ")\n";

    return 0;
}