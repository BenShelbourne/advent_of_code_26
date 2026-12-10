#include "../common/map.h"
#include <algorithm>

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
}

int main(int argc, char** argv) {
    Map<char> map = Map<char>("resources/test.txt");
    uint64_t result = 0;

    bool changes = true;
    while(changes) {
        changes = addTraces(&map);
    }

    std::cout << "Part1: " << result << "\n";

    return 0;
}