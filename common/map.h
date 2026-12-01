#include <iostream>

class Map {
    std::vector<std::vector<int>> rows;

public:
    Map(const char* filename, const char delimeter);

    int get(const int x, const int y);
    size_t width();
    size_t length();

    virtual ~Map();
};