#include <iostream>

template<class T>
class Map {
    std::vector<std::vector<T>> rows;

public:
    Map(const char* filename, char delimeter = '\n');

    T get(const int x, const int y);
    size_t width();
    size_t length();

    virtual ~Map();
};