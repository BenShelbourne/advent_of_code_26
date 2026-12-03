#include "../common/map.h"

int findSquares(std::vector<std::pair<int,int>> trees, Map<char> map) {
    int counter = 0;
    for (int i = 0; i < trees.size(); i++) {
        for (int j = i + 1; j < trees.size(); j++) {
            if(trees[i].second == trees[j].second) {
                int side = trees[j].first - trees[i].first;
                int bottomY = trees[i].second + side;
                if (bottomY < map.length() && 
                    map.get(trees[i].first, bottomY) == '#' 
                    && map.get(trees[j].first, bottomY) == '#') {
                    counter++;
                } 
            }
        }
    }
    return counter;
}

int main(int argc, char** argv) {
    Map<char> map = Map<char>("resources/actual.txt", '\n');
    int result = 0;

    //make pairs of each row
    std::vector<std::pair<int,int>> trees;
    for (int i = 0; i < map.length(); i++) {
        for (int j = 0; j < map.width(); j++) {
            if(map.get(j, i) == '#') {
                trees.push_back({j,i});
            }
        }
    }

    result += findSquares(trees, map);

    std::cout << result << "\n";

    return 0;
}