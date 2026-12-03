#include "../common/map.h"
#include <algorithm>
#include <array>
#include <set>

using Point = std::pair<int, int>;
using Square = std::array<Point, 4>;

void findSquareFromLine(Map<char> map, std::pair<int, int> p1, std::pair<int, int> p2, std::set<Square>& squares) {
    int x1 = p1.first;
    int x2 = p2.first;
    int y1 = p1.second;
    int y2 = p2.second;

    int dx = x2 - x1;
    int dy = y2 - y1;

    // (-dy, dx)   // square on one side
    if (x1 - dy > -1 && x1 - dy < map.width()
         && y1 + dx < map.length() && y1 + dx > -1
         && x2 - dy < map.width()  && x2 - dy > -1
         && y2 + dx > -1 && y2 + dx < map.length()) {
            if (map.get(x1 - dy,y1 + dx) == '#' && map.get(x2 - dy,y2 + dx) == '#') {
                Square square {{
                    p1,
                    p2,
                    {x1 - dy, y1 + dx},
                    {x2 - dy, y2 + dx}
                }};

                std::sort(square.begin(), square.end());
                squares.insert(square);
            }
         }
    // (dy, -dx)   // square on the other side
}

void lookLeft(Map<char> map, std::pair<int,int> point, std::set<Square>& squares) {
    for(int i = point.second; i < map.length(); i++) {
        for (int j = point.first - 1; j > -1; j--) {
            if(map.get(j,i) == '#') {
                findSquareFromLine(map, point, {j,i}, squares);
            }
        }
    } 
}

void lookRight(Map<char> map, std::pair<int,int> point, std::set<Square>& squares) {
    for(int i = point.second; i < map.length(); i++) {
        for (int j = point.first + 1; j < map.width(); j++) {
            if(map.get(j,i) == '#') {
                findSquareFromLine(map, point, {j,i}, squares);
            }
        }
    } 
}

void findLine(std::vector<std::pair<int,int>> trees, Map<char> map, std::set<Square>& squares) {
    for(int i = 0; i < trees.size(); i++) {
        lookLeft(map, trees[i], squares);
        lookRight(map, trees[i], squares);
    }
}

int main(int argc, char** argv) {
    Map<char> map = Map<char>("resources/actual.txt", '\n');
    int part1 = 0;
    int part2 = 0;

    std::vector<std::pair<int,int>> trees;
    std::set<Square> squares;
    for (int i = 0; i < map.length(); i++) {
        for (int j = 0; j < map.width(); j++) {
            if(map.get(j, i) == '#') {
                trees.push_back({j,i});
            }
        }
    }

    findLine(trees, map, squares);

    std::cout << part1 << "\n";
    std::cout << squares.size() << "\n";

    return 0;
}