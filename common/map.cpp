#include "map.h"
#include <fstream>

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