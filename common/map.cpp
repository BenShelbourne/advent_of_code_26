#include "map.h"
#include <fstream>

template<>
Map<int>::Map(const char* filename, char delimeter) {
    std::ifstream file(filename);

    if (file.is_open()) {
        std::string line;
        std::vector<int> row;
        while(getline(file, line, delimeter)) {
            row.push_back(std::stoi(line));
        }
        rows.push_back(row);
    }
}

template<>
Map<std::string>::Map(const char* filename, char delimeter) {
    std::ifstream file(filename);

    if (file.is_open()) {
        std::string line;
        std::vector<std::string> row;
        while(getline(file, line, delimeter)) {
            row.push_back(line);
        }
        rows.push_back(row);
    }
}

template<>
Map<char>::Map(const char* filename, char delimeter) {
    std::ifstream file(filename);

    if(file.is_open()) {
        std::string line;
        while (getline(file, line, delimeter)) {
            std::vector<char> row;
            for (size_t i = 0; i < line.size(); i++) {
                row.push_back(line[i]);
            }
            rows.push_back(row);
        }
    }
}