#include <iostream>

template<class T>
class Map {
    std::vector<std::vector<T>> rows;

public:
    Map(const char* filename, const char delimeter);

    T get(const int x, const int y);
    size_t width();
    size_t length();

    virtual ~Map();
};