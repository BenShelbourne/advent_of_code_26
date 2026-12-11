#include "../common/map.h"
#include <algorithm>
#include <map>
#include <queue>

using Point = std::pair<int, int>;

void removeElement(std::vector<char>* possible, const char& target) {
    possible->erase(std::remove(possible->begin(), possible->end(), target), possible->end());
}

void removeBar(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (y == 0 || y == map->length() -1 ) {
        removeElement(possible, '|');
        return;
    }

    if (map->get(x, y - 1) == 'L' || map->get(x, y - 1) == 'J' ||
        map->get(x, y + 1) == 'F' || map->get(x, y + 1) == '7' ||
        map->get(x, y - 1) == '#' || map->get(x, y + 1) == '#' ||
        map->get(x, y + 1) == '-' || map->get(x, y - 1) == '-') {
            removeElement(possible, '|');
            return;
        }

    if (x > 0 && x < map->width() - 1) {
        if (map->get(x + 1, y) == '-' || map->get(x - 1, y) == '-' ||
            map->get(x + 1, y) == '7' || map->get(x - 1, y) == 'F' ||
            map->get(x + 1, y) == 'J' || map->get(x - 1, y) == 'L') {
            removeElement(possible, '|');
            return;
        }
    } else if (x == 0) {
        if (map->get(x + 1, y) == '-' || map->get(x + 1, y) == '7' || map->get(x + 1, y) == 'J') {
            removeElement(possible, '|');
            return;
        }
    } else {
        if (map->get(x - 1, y) == '-' || map->get(x - 1, y) == 'F' || map->get(x - 1, y) == 'L') {
            removeElement(possible, '|');
            return;            
        }
    }
}

void removeDash(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (x == 0 || x == map->width() - 1) {
        removeElement(possible, '-');
        return;
    }

    if (map->get(x + 1, y) == '|' || map->get(x - 1, y) == '|' ||
        map->get(x + 1, y) == 'F' || map->get(x - 1, y) == '7' ||
        map->get(x + 1, y) == 'L' || map->get(x - 1, y) == 'J' ||
        map->get(x + 1, y) == '#' || map->get(x - 1, y) == '#') {
            removeElement(possible, '-');
            return;
    }

    if (y > 0 && y < map->length() - 1) {
        if (map->get(x, y + 1) == '|' || map->get(x, y - 1) == '|' ||
            map->get(x, y + 1) == 'L' || map->get(x, y - 1) == 'F' ||
            map->get(x, y + 1) == 'J' || map->get(x, y - 1) == '7') {
            removeElement(possible, '-');
            return;
        }
    } else if (y == 0) {
        if (map->get(x, y + 1) == '|' || map->get(x, y + 1) == 'L' || map->get(x, y + 1) == 'J') {
            removeElement(possible, '-');
            return;
        }
    } else {
        if (map->get(x, y - 1) == '|' || map->get(x, y - 1) == 'F' || map->get(x, y - 1) == '7') {
            removeElement(possible, '-');
            return;
        }
    }
}

void removeF(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (x == map->width() - 1 || y == map->length() - 1) {
        removeElement(possible, 'F');
        return;        
    }

    if (map->get(x + 1, y) == '|' || map->get(x + 1, y) == 'L' ||
        map->get(x + 1, y) == '#' || map->get(x + 1, y) == 'F' ||
        map->get(x, y + 1) == '-' || map->get(x, y + 1) == 'F' ||
        map->get(x, y + 1) == '7' || map->get(x, y + 1) == '#') {
            removeElement(possible, 'F');
            return;  
        }
    
    if (x > 0 && y > 0) {
        if (map->get(x - 1, y) == '-' || map->get(x - 1, y) == 'F' ||
            map->get(x - 1, y) == 'L' || map->get(x, y - 1) == 'F' ||
            map->get(x, y - 1) == '7' || map->get(x, y - 1) == '|') {
                removeElement(possible, 'F');
                return;
            }
    } else if (x == 0 && y > 0) {
        if (map->get(x, y - 1) == 'F' || map->get(x, y - 1) == '7' || map->get(x, y - 1) == '|') {
                removeElement(possible, 'F');
                return;
            }
    } else if (x > 0 && y == 0) {
        if (map->get(x - 1, y) == '-' || map->get(x - 1, y) == 'F' || map->get(x - 1, y) == 'L') {
                removeElement(possible, 'F');
                return;
            }
    }
}

void removeSeven(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (x == 0 || y == map->length() - 1) {
        removeElement(possible, '7');
        return;
    }

    if (map->get(x - 1, y) == '|' || map->get(x - 1, y) == '7' ||
        map->get(x - 1, y) == 'J' || map->get(x - 1, y) == '#' ||
        map->get(x, y + 1) == '-' || map->get(x, y + 1) == 'F' ||
        map->get(x, y + 1) == '7' || map->get(x, y + 1) == '#') {
            removeElement(possible, '7');
            return;            
        }

    if (x < map->width() - 1 && y > 0) {
        if (map->get(x + 1, y) == '-' || map->get(x + 1, y) == '7' ||
            map->get(x + 1, y) == 'J' || map->get(x, y - 1) == '7' ||
            map->get(x, y - 1) == 'F' || map->get(x, y - 1) == '|') {
                removeElement(possible, '7');
                return; 
            }
    } else if (x == map->width() - 1 && y > 0) {
        if (map->get(x, y - 1) == '7' || map->get(x, y - 1) == 'F' || map->get(x, y - 1) == '|') {
                removeElement(possible, '7');
                return; 
            }
    } else if (x < map->width() - 1 && y == 0) {
        if (map->get(x + 1, y) == '-' || map->get(x + 1, y) == '7' || map->get(x + 1, y) == 'J') {
                removeElement(possible, '7');
                return; 
            }
    }
}

void removeL(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (x == map->width() - 1 || y == 0) {
        removeElement(possible, 'L');
        return;
    }

    if (map->get(x + 1, y) == '|' || map->get(x + 1, y) == 'F' ||
        map->get(x + 1, y) == 'L' || map->get(x + 1, y) == '#' ||
        map->get(x, y - 1) == '-' || map->get(x, y - 1) == 'L' ||
        map->get(x, y - 1) == 'J' || map->get(x, y - 1) == '#') {
            removeElement(possible, 'L');
            return;
        }

    if (x > 0 && y < map->length() - 1) {
        if (map->get(x - 1, y) == '-' || map->get(x - 1, y) == 'F' ||
            map->get(x - 1, y) == 'L' || map->get(x, y + 1) == 'L' ||
            map->get(x, y + 1) == 'J' || map->get(x, y + 1) == '|') {
                removeElement(possible, 'L');
                return;
            }
    } else if (x == 0 & y < map->length() - 1) {
        if (map->get(x, y + 1) == 'L' || map->get(x, y + 1) == 'J' || map->get(x, y + 1) == '|') {
                removeElement(possible, 'L');
                return;
            }
    } else if (x > 0 && y == map->length() - 1) {
        if (map->get(x - 1, y) == '-' || map->get(x - 1, y) == 'F' || map->get(x - 1, y) == 'L' ) {
                removeElement(possible, 'L');
                return;
            }
    }

}

void removeJ(Map<char>* map, std::vector<char>* possible, size_t x, size_t y) {
    if (x == 0 || y == 0) {
        removeElement(possible, 'J');
        return;
    }

    if (map->get(x - 1, y) == '|' || map->get(x - 1, y) == '7' ||
        map->get(x - 1, y) == 'J' || map->get(x - 1, y) == '#' ||
        map->get(x, y - 1) == '-' || map->get(x, y - 1) == 'L' ||
        map->get(x, y - 1) == 'J' || map->get(x, y - 1) == '#') {
            removeElement(possible, 'J');
            return;
        }

    if (x < map->width() - 1 && y < map->length() - 1) {
        if (map->get(x + 1, y) == '-' || map->get(x + 1, y) == '7' ||
            map->get(x + 1, y) == 'J' || map->get(x, y + 1) == 'L' ||
            map->get(x, y + 1) == 'J' || map->get(x, y + 1) == '|') {
                removeElement(possible, 'J');
                return;
            }
    } else if (x == map->width() - 1 && y < map->length() - 1) {
        if (map->get(x, y + 1) == 'L' || map->get(x, y + 1) == 'J' || map->get(x, y + 1) == '|') {
                removeElement(possible, 'J');
                return;
            }        
    } else if (x < map->width() - 1 && y == map->length() - 1) {
        if (map->get(x + 1, y) == '-' || map->get(x + 1, y) == '7' || map->get(x + 1, y) == 'J') {
                removeElement(possible, 'J');
                return;
            }
    }
}

bool addTraces(Map<char>* map) {
    bool changed = false;
    for(size_t y = 0; y < map->length(); ++y) {
        for(size_t x = 0; x < map->width(); ++x) {
            std::vector<char> possible {'|', '-', 'F', '7', 'L', 'J'};
            if(map->get(x, y) == '.') {
                removeBar(map, &possible, x, y);
                removeDash(map, &possible, x, y);
                removeF(map, &possible, x, y);
                removeSeven(map, &possible, x, y);
                removeL(map, &possible, x, y);
                removeJ(map, &possible, x, y);

                if (possible.size() == 1) {
                    map->set(x, y, possible[0]);
                    changed = true;
                }
            }
        }
    }
    return changed;
}

bool validateMap(Map<char> map);

bool viableMap(Map<char>& map) {
    const std::map<char, std::vector<Point>> directions {
        {'|', {{0,-1}, {0,1}}}, {'-', {{-1,0}, {1,0}}},
        {'F', {{1,0}, {0,1}}}, {'7', {{-1,0}, {0,1}}},
        {'L', {{1,0}, {0,-1}}}, {'J', {{-1,0}, {0,-1}}}
    };
    size_t cells = 0;
    bool complete = true;
    for (size_t y = 0; y < map.length(); ++y) {
        for (size_t x = 0; x < map.width(); ++x) {
            if (map.get(x, y) != '#') ++cells;
            if (map.get(x, y) != '.') continue;
            complete = false;
            std::vector<char> possible {'|', '-', 'F', '7', 'L', 'J'};
            removeBar(&map, &possible, x, y);
            removeDash(&map, &possible, x, y);
            removeF(&map, &possible, x, y);
            removeSeven(&map, &possible, x, y);
            removeL(&map, &possible, x, y);
            removeJ(&map, &possible, x, y);
            if (possible.empty()) return false;
        }
    }
    if (complete) return validateMap(map);

    // An open component may connect later; a closed one cannot grow.
    std::map<Point, bool> visited;
    for (size_t y = 0; y < map.length(); ++y) {
        for (size_t x = 0; x < map.width(); ++x) {
            Point start {static_cast<int>(x), static_cast<int>(y)};
            if (!directions.count(map.get(x, y)) || visited.count(start)) continue;
            std::queue<Point> q;
            q.push(start);
            visited[start] = true;
            bool closed = true;
            size_t reached = 0;
            while (!q.empty()) {
                Point current = q.front();
                q.pop();
                ++reached;
                for (Point offset : directions.at(map.get(current.first, current.second))) {
                    Point next {current.first + offset.first, current.second + offset.second};
                    if (next.first < 0 || next.second < 0 ||
                        next.first >= map.width() || next.second >= map.length()) return false;
                    char trace = map.get(next.first, next.second);
                    if (trace == '.') { closed = false; continue; }
                    if (!directions.count(trace)) return false;
                    const auto& connections = directions.at(trace);
                    Point reverse {-offset.first, -offset.second};
                    if (std::find(connections.begin(), connections.end(), reverse) == connections.end()) return false;
                    if (!visited.count(next)) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
            if (closed && reached < cells) return false;
        }
    }
    return true;
}

bool findFullMap(std::vector<Map<char>>* universes) {
    std::vector<Map<char>> newUniverses = *universes;
    bool changed = false;
    for (size_t i = 0; i < universes->size(); ++i) {
        Map<char> universe = universes->at(i);
        bool done = false;
        for (size_t y = 0; y < universe.length() && !done; ++y) {
            for (size_t x = 0; x < universe.width(); ++x) {
                std::vector<char> possible {'|', '-', 'F', '7', 'L', 'J'};
                if(universe.get(x, y) == '.') {
                    removeBar(&universe, &possible, x, y);
                    removeDash(&universe, &possible, x, y);
                    removeF(&universe, &possible, x, y);
                    removeSeven(&universe, &possible, x, y);
                    removeL(&universe, &possible, x, y);
                    removeJ(&universe, &possible, x, y);

                    if (possible.size() > 0) {
                        for (char p : possible) {
                            std::vector<std::vector<char>> rows = universe.getRows();
                            rows[y][x] = p;
                            Map<char> newUniverse = Map<char>(rows);
                            while (addTraces(&newUniverse)) {}
                            if (viableMap(newUniverse)) {
                                newUniverses.push_back(newUniverse);
                            }
                        }
                        done = true;
                        changed = true;
                        newUniverses.erase(std::remove(newUniverses.begin(), newUniverses.end(), universe), newUniverses.end());
                        break;
                    } else {
                        done = true;
                        changed = true;
                        newUniverses.erase(std::remove(newUniverses.begin(), newUniverses.end(), universe), newUniverses.end());
                        break;
                    }
                    
                }
            }
        }
    }
    *universes = newUniverses;
    return changed;
}

bool validateMap(Map<char> map) {
    std::map<Point, bool> visited;
    std::queue<Point> q;
    size_t cells = 0;
    Point start;
    for (size_t y = 0; y < map.length(); ++y) {
        for (size_t x = 0; x < map.width(); ++x) {
            char trace = map.get(x, y);
            if (trace == '.') return false;
            if (trace != '#') {
                if (cells == 0) start = {static_cast<int>(x), static_cast<int>(y)};
                ++cells;
            }
        }
    }
    if (cells == 0) return false;
    size_t reached = 0;
    q.push(start);

    while (!q.empty()) {
        Point currentVertex = q.front();
        q.pop();
        int x = currentVertex.first;
        int y = currentVertex.second;
        if (x < 0 || y < 0 || x >= map.width() || y >= map.length()) {
            return false;
        }
        if (visited.count(currentVertex)) continue;
        visited[currentVertex] = true;
        switch (map.get(x, y)) {
            case '|':
                q.push({x, y - 1});
                q.push({x, y + 1});
                break;
            case '-':
                q.push({x - 1, y});
                q.push({x + 1, y});
                break;
            case 'F':
                q.push({x + 1, y});
                q.push({x, y + 1});
                break;
            case '7':
                q.push({x - 1, y});
                q.push({x, y + 1});
                break;
            case 'L':
                q.push({x + 1, y});
                q.push({x, y - 1});
                break;
            case 'J':
                q.push({x - 1, y});
                q.push({x, y - 1});
                break;
            case '#':
                continue;
            default:
                return false;
        }
        ++reached;
    }
    return reached == cells;
}

uint64_t calcMap(Map<char> map) {
    uint64_t result = 0;
        for(size_t y = 0; y < map.length(); ++y) {
            for(size_t x = 0; x < map.width(); ++x) {
                std::cout << map.get(x, y);
                uint64_t base;
                switch (map.get(x, y)) {
                case '|':
                    base = 2;
                    break;
                case '-':
                    base = 3;
                    break;
                case 'F':
                    base = 5;
                    break;
                case '7':
                    base = 7;
                    break;
                case 'L':
                    base = 11;
                    break;
                case 'J':
                    base = 13;
                    break;
                default:
                    base = 0;
                    break;
                }
                result += (1 + y + (x * 1000)) * base;
            }
        std::cout << "\n";
    }
    return result;
}

int main(int argc, char** argv) {
    Map<char> map = Map<char>("resources/actual.txt");

    bool changes = true;
    while(changes) {
        changes = addTraces(&map);
    }

    uint64_t part1 = calcMap(map);

    std::vector<Map<char>> universes {map};
    findFullMap(&universes);

    changes = true;
    while(changes) {
        changes = findFullMap(&universes);
    }

    uint64_t part2;
    for (Map<char> universe : universes) {
        if (validateMap(universe)) {
            part2 = calcMap(universe);
        }
    }

    std::cout << "Part1: " << part1 << "\n";
    std::cout << "Part2: " << part2 << "\n";

    return 0;
}