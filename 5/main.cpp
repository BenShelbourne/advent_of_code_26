#include <string>
#include "../common/utils.cpp"
#include <iostream>
#include <set>

using Buttons = std::vector<std::string>;

void trimBrackets(std::string& button) {
    if (button[0] == '[') {
        button.erase(0,1);
    }

    if (button[button.length() - 1] == ']') {
        button.erase(button.length() - 1,1);
    }
}

std::vector<Buttons> getCombinations(Buttons& buttons, int combinationLength) {
    std::vector<Buttons> combos;
    for(int i = 0; i < buttons.size(); i++) {
        trimBrackets(buttons[i]);
        Buttons combo {buttons[i]};
        if (combinationLength > 1) {
            // getNext(0, &combo, buttons, combinationLength);
        }
        combos.push_back(combo);
    }

    return combos;
}

int apply(int base, std::string button) {
    if (button == "oct") {
        int octal = 0, remainder, i = 1;
        while(base != 0) {
            remainder = base % 8;
            octal += remainder * i;
            base /= 8;
            i *= 10;
        }
        base = octal;
    } else if (button == "bksp") {
        base = floor(base/10);
    } else if (button[0] == '*') {
        int num = (int)button.at(1) - 48; // ASCII starts at 48
        base = base * num;
    } else if (button.length() == 1) {
        base = base * 10 + std::atoi(button.c_str());
    } else if (button[0] == '/') {
        int num = (int)button.at(1) - 48; // ASCII starts at 48
        base = floor(base / num);
    } else {
        std::string s = std::to_string(base);
        char target = button.at(0);
        char change = button.at(button.size() - 1);
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == target) {
                s[i] = change;
            }
        }
        base = std::atoi(s.c_str());
    }

    return base;
}

void applyCombinations(std::vector<Buttons>& combinations, std::set<int>& numbers, int base) {
    for(int i = 0; i < combinations.size(); i++) {
        // all combinations
        for(int j = 0; j < combinations[i].size(); j++) {
            // each combination
            Buttons combo = combinations[i];
            int result = base;
            for(int k = 0; k < combo.size(); k++) {
                // apply combo[k] to base
                result = apply(result, combo[k]);
            }
            numbers.insert(result);
        }
    }
}

Buttons findBases(Buttons buttons) {
    Buttons bases;
    for(std::string button : buttons) {
        trimBrackets(button);
        if(button.length() == 1) {
            bases.push_back(button);
        } else if (button.find("->") != -1 && button.find("0") == 0) {
            bases.push_back(button.substr(button.size() - 1, 1));
        }
    }
    return bases;
}

int main(int argc, char** argv) {
    Buttons buttons = readFileToStringVector("resources/actual.txt");
    int part1 = 0;

    // find all bases
    Buttons bases = findBases(buttons);
    // add bases to set
    std::set<int> numbers {0};
    for (std::string base : bases) {
        trimBrackets(base);
        int numbase = std::atoi(base.c_str());
        numbers.insert(numbase);
        // apply all single combinations
        std::vector<Buttons> singles = getCombinations(buttons, 1);
        applyCombinations(singles, numbers, numbase);
        // apply all double combinations
        std::vector<Buttons> doubles;
        for(size_t i = 0; i < singles.size(); ++i) {
            for(size_t j = 0; j < singles.size(); ++j) {
                Buttons d {singles[i][0], singles[j][0]};
                doubles.push_back(d);
            }
        }
        applyCombinations(doubles, numbers, numbase);
    }

    for(int number : numbers) {
        part1 += number;
        std::cout << number << "\n";
    }

    std::cout << "Part1: " << part1 << "\n";

    return 0;
}