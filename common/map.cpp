#include "map.h"
#include <fstream>

Map<int>::Map(const char* filename, const char delimeter) {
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

Map<std::string>::Map(const char* filename, const char delimeter) {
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

template<class T>
T Map<T>::get(const int x, const int y) {
    return rows[y][x];
}

template<class T>
size_t Map<T>::width() {
    return rows[0].size();
}

template<class T>
size_t Map<T>::length() {
    return rows.size();
}

template<class T>
Map<T>::~Map() {}