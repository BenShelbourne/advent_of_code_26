#include <string>
#include "../common/utils.cpp"
#include <iostream>
#include <set>
#include <queue>

using Buttons = std::vector<std::string>;

void trimBrackets(std::string& button) {
    if (button[0] == '[') {
        button.erase(0,1);
    }

    if (button[button.length() - 1] == ']') {
        button.erase(button.length() - 1,1);
    }
}

int apply(int base, const std::string& button) {
    if (button == "oct") {
        int octal = 0, remainder, i = 1;
        int originalDec = base;
        while(originalDec != 0) {
            remainder = originalDec % 8;
            octal += remainder * i;
            originalDec /= 8;
            i *= 10;
        }
        base = octal > 9999 ? base : octal;
    } else if (button == "bksp") {
        base = base / 10;
    } else if (button[0] == '*') {
        int num = (int)button.at(1) - 48; // ASCII starts at 48
        base = base * num > 9999 ? base : base * num;
    } else if (button.length() == 1) {
        int result = base * 10 + std::atoi(button.c_str());
        base = result > 9999 ? base : result;
    } else if (button[0] == '/') {
        int num = (int)button.at(1) - 48; // ASCII starts at 48
        base = base / num;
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

int main(int argc, char** argv) {
    Buttons buttons = readFileToStringVector("resources/actual.txt");
    int part2 = 0;

    for (std::string& button : buttons) {
        trimBrackets(button);
    }

    std::set<int> numbers {0};
    std::queue<int> pending;
    pending.push(0);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();

        for (const std::string& button : buttons) {
            int result = apply(current, button);
            // Explore each display value only once, even if many paths reach it.
            if (numbers.insert(result).second) {
                pending.push(result);
            }
        }
    }

    for(int number : numbers) {
        part2 += number;
    }

    std::cout << "Part2: " << part2 << "\n";

    return 0;
}