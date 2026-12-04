#include <iostream>
#include "../common/utils.cpp"

using InstructionSet = std::vector<std::vector<char>>;

bool compareInstructions(std::vector<char> pattern, const std::vector<char>& instructions) {
    for (size_t i = 0; i < instructions.size(); i += pattern.size()) {
        for (size_t j = 0; j < pattern.size() && i + j < instructions.size(); j++) {
            char actual = instructions[i + j];

            if (actual == '?') {
                continue;
            }

            if (pattern[j] == '?') {
                pattern[j] = actual;
            } else if (pattern[j] != actual) {
                return false;
            }
        }
    }
    return true;
}

void trimInstructions(std::vector<char>* instructions) {
    // find first non-?
    int firstIdx = 0;
    for(int i = 0; i < instructions->size(); i++) {
        if(instructions->at(i) != '?') {
            firstIdx = i;
            break;
        }
    }
    instructions->erase(instructions->begin(), instructions->begin()+firstIdx);
}

// returns the fewest possible instructions that repeat 
int findRepeatInstructions(std::vector<char>& instructions) {
    // trimInstructions(&instructions);
    if(instructions.size() == 1){
        return 1;
    }
    // best approach, increase pattern length each time matching against the rest of the string

    std::vector<char> fewest{instructions[0]};
    for (int i = 1; i < instructions.size(); i++) {
        if(compareInstructions(fewest, instructions)) {
            return fewest.size();
        }
        fewest.push_back(instructions[i]);
    }

    for (int i = 0; i < fewest.size(); i++) {
        std::cout << fewest[i];
    }
    std::cout << "\n";
    return fewest.size();
}

int main(int argc, char** argv) {
    InstructionSet instructions = readFileToCharVectorLines("resources/actual.txt");
    std::vector<char> p2Instructions = readFileToCharVector("resources/actual.txt");
    int part1 = 0;
    int part2 = 0;


    for (int i = 0; i < instructions.size(); i++) {
        part1 += findRepeatInstructions(instructions[i]);
    }

    part2 += findRepeatInstructions(p2Instructions);

    std::cout << "Part 1: " << part1 << "\n";
    std::cout << "Part 2: " << part2 << "\n";

    return 0;
}