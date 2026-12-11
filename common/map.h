#include <iostream>

template<class T>
class Map {
    std::vector<std::vector<T>> rows;

public:
    Map(const char* filename, char delimeter = '\n');
    Map(std::vector<std::vector<T>> r) : rows(r) {};

    T get(const int x, const int y);
    void set(const int x, const int y, T val);
    size_t width();
    size_t length();
    std::vector<std::vector<T>> getRows() {return rows;} ;

    bool operator==(const Map<T>& other) const {
        return rows == other.rows;
    }

    virtual ~Map() = default;
};

template<class T>
T Map<T>::get(const int x, const int y) {
    return rows[y][x];
}

template<class T>
void Map<T>::set(const int x, const int y, T val) {
    rows[y][x] = val;
}


template<class T>
size_t Map<T>::width() {
    return rows[0].size();
}

template<class T>
size_t Map<T>::length() {
    return rows.size();
}

template<>
Map<char>::Map(const char* filename, char delimeter);

template<>
Map<int>::Map(const char* filename, char delimeter);

template<>
Map<std::string>::Map(const char* filename, char delimeter);