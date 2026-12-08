#include <fstream>
#include <regex>
#include <iostream>


// instruction
std::regex SEED{R"(Seed: ([a-zA-Z]+))"};
std::regex START(R"(Password start: ([0-9]+))");
std::regex LENGTH(R"(Password length: ([0-9]+))");

int main(int argc, char** argv) {
    std::ifstream file("resources/actual.txt");

    std::string seed;
    uint32_t start;
    uint32_t length;

    if (file.is_open()) {
        std::string line;
        while(getline(file, line)) {
            std::smatch matches;
            if (std::regex_search(line, matches, SEED)) {
                seed = matches[1];
            } else if (std::regex_search(line, matches, START)) {
                std::string s = matches[1];
                start = std::atoi(s.c_str());
            } else if (std::regex_search(line, matches, LENGTH)) {
                std::string l = matches[1];
                length = std::atoi(l.c_str());
            }
        }
    }

    uint32_t finish = start + length;
    size_t i = 0;
    while(seed.size() < finish) {
        std::string append = seed.substr(i, i + 1);
        for (int j = append.size() - 1; j >= 0; --j) {
            seed.push_back(append[j]);
        }
        ++i;
    }

    std::string p = seed.substr(start - 1, length);

    std::cout << "Part1: " << p << "\n";

    return 0;
}