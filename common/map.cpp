#include "map.h"
#include <fstream>

Map::Map(const char* filename, const char delimeter) {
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

int Map::get(const int x, const int y) {
    return rows[y][x];
}

size_t Map::width() {
    return rows[0].size();
}

size_t Map::length() {
    return rows.size();
}

Map::~Map() {}