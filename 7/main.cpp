#include "../common/utils.cpp"
#include <regex>
#include <iostream>
#include <map>
#include <set>

using Instructions = std::vector<std::string>;
using CoOrdinates = std::pair<int, int>;

// ([a-zA-Z]+) is between ([a-zA-Z]+) and ([a-zA-Z]+)
std::regex IS_BETWEEN{R"(([a-zA-Z]+) is between ([a-zA-Z]+) and ([a-zA-Z]+))"};
// ([a-zA-Z]+) is at (([0-9]+),([0-9]+))
std::regex IS_AT{R"(([a-zA-Z]+) is at (([0-9]+),([0-9]+)))"};
// ([a-zA-Z]+) is (([-|+]?[0-9]+),([-|+]?[0-9]+)) from ([a-zA-Z]+)
std::regex IS_FROM{R"(([a-zA-Z]+) is (([-|+]?[0-9]+),([-|+]?[0-9]+)) from ([a-zA-Z]+))"};
// ([a-zA-Z]+) is 2([a-zA-Z]+) - ([a-zA-Z]+)
std::regex IS_2A(R"(([a-zA-Z]+) is 2 ([a-zA-Z]+) - ([a-zA-Z]+))");
// instruction
std::regex INSTRUCTION{R"(^([a-zA-Z]+))"};

int applyDiff(int from, std::string to) {
    if(to.front() == '+') {
        to.erase(0,1);
        return from + std::atoi(to.c_str());
    } else if (to.front() == '-') {
        to.erase(0,1);
        return from - std::atoi(to.c_str());
    }
}

void replaceAll(std::string from, std::string& to, Instructions* instructions) {
    std::regex FROM{"\\b" + from + "\\b"};
    for(size_t i = 0; i < instructions->size(); ++i) {
        instructions->at(i) = std::regex_replace(instructions->at(i), FROM, to);
    }
}

void flipSign(std::string& ord) {
    if (ord[0] == '+') {
        ord[0] = '-';
    } else if (ord[0] == '-') {
        ord[0] = '+';
    }
}

Instructions normaliseInstructions(Instructions& instructions) {
    Instructions ret = instructions;
    for(std::string& instruction : instructions) {
        std::smatch matches;
        if (std::regex_search(instruction, matches, IS_BETWEEN)) {
            std::string a = matches[1];
            std::string b = matches[2];
            std::string c = matches[3];
            ret.push_back(b + " is 2 " + a + " - " + c);
            ret.push_back(c + " is 2 " + a + " - " + b);
        } else if (std::regex_search(instruction, matches, IS_FROM)) {
            std::string x = matches[3];
            std::string y = matches[4];
            flipSign(x);
            flipSign(y);
            std::string from = matches[5];
            std::string to = matches[1];
            ret.push_back(from + " is " + x + "," + y + " from " + to);
        }
    }
    return ret;
}

Instructions simplifyInstructions(Instructions instructions) {
    bool changed;
    do {
        changed = false;
        std::map<std::pair<std::string, std::string>, std::string> midpoints;
        std::map<std::pair<std::string, std::string>, std::string> others;
        for (const std::string& instruction : instructions) {
            std::smatch matches;
            if (!std::regex_search(instruction, matches, IS_BETWEEN)) continue;
            std::string a = matches[1];
            std::string b = matches[2];
            std::string c = matches[3];
            std::pair<std::string, std::string> endpoints =
                b < c ? std::make_pair(b, c) : std::make_pair(c, b);
            std::string from;
            std::string to;
            if (midpoints.count(endpoints) && midpoints.at(endpoints) != a) {
                from = a;
                to = midpoints.at(endpoints);
            } else if (others.count({a, b}) && others.at({a, b}) != c) {
                from = c;
                to = others.at({a, b});
            } else if (others.count({a, c}) && others.at({a, c}) != b) {
                from = b;
                to = others.at({a, c});
            }

            if (!from.empty()) {
                // Keep the externally requested target name available for lookup.
                if (from == "SHOVEL") std::swap(from, to);
                replaceAll(from, to, &instructions);
                changed = true;
                break; // Rebuild the lookup maps using the updated names.
            }
            midpoints[endpoints] = a;
            others[{a, b}] = c;
            others[{a, c}] = b;
        }
    } while (changed);

    // Keep every distinct constraint; only exact duplicates are redundant.
    std::set<std::string> seen;
    Instructions result;
    for (const std::string& instruction : instructions) {
        if (seen.insert(instruction).second) result.push_back(instruction);
    }
    return result;
}

// Midpoints inherit the average of the offsets between their endpoints.
Instructions addMidpointOffsets(Instructions instructions) {
    struct Midpoint { std::string name, first, second; };
    std::vector<Midpoint> midpoints;
    std::map<std::pair<std::string, std::string>, CoOrdinates> offsets;
    for (const std::string& instruction : instructions) {
        std::smatch matches;
        if (std::regex_search(instruction, matches, IS_BETWEEN)) {
            midpoints.push_back({matches[1], matches[2], matches[3]});
        } else if (std::regex_search(instruction, matches, IS_FROM)) {
            int x = std::stoi(matches[3]);
            int y = std::stoi(matches[4]);
            offsets[{matches[1], matches[5]}] = {x, y};
            offsets[{matches[5], matches[1]}] = {-x, -y};
        }
    }
    auto getOffset = [&](const std::string& a, const std::string& b,
                         CoOrdinates& result) {
        if (a == b) { result = {0, 0}; return true; }
        auto it = offsets.find({a, b});
        if (it == offsets.end()) return false;
        result = it->second;
        return true;
    };
    auto signedNumber = [](int n) {
        return (n >= 0 ? "+" : "") + std::to_string(n);
    };
    std::set<std::string> seen(instructions.begin(), instructions.end());
    bool changed;
    do {
        changed = false;
        for (size_t i = 0; i < midpoints.size(); ++i) {
            for (size_t j = i + 1; j < midpoints.size(); ++j) {
                const auto& a = midpoints[i];
                const auto& b = midpoints[j];
                if (a.name == b.name) continue;
                // Either ordering of a midpoint's endpoints is equivalent.
                for (int swapped = 0; swapped < 2; ++swapped) {
                    CoOrdinates u, v;
                    if (!getOffset(a.first, swapped ? b.second : b.first, u) ||
                        !getOffset(a.second, swapped ? b.first : b.second, v)) continue;
                    int x = u.first + v.first;
                    int y = u.second + v.second;
                    // The instruction format represents integer offsets only.
                    if (x % 2 != 0 || y % 2 != 0) continue;
                    x /= 2;
                    y /= 2;
                    if (offsets.count({a.name, b.name})) continue;
                    offsets[{a.name, b.name}] = {x, y};
                    offsets[{b.name, a.name}] = {-x, -y};
                    std::string forward = a.name + " is " + signedNumber(x) + "," +
                        signedNumber(y) + " from " + b.name;
                    std::string inverse = b.name + " is " + signedNumber(-x) + "," +
                        signedNumber(-y) + " from " + a.name;
                    if (seen.insert(forward).second) instructions.push_back(forward);
                    if (seen.insert(inverse).second) instructions.push_back(inverse);
                    changed = true;
                }
            }
        }
    } while (changed);
    return instructions;
}

void getKnownInstructions(Instructions& instructions, std::map<std::string, CoOrdinates>* coOrds) {
    // what if we just gather all known co-ordinates ?
    for(std::string& instruction : instructions) {
        std::smatch matches;
        if(std::regex_search(instruction, matches, IS_AT)) {
            std::string x = matches[3];
            std::string y = matches[4];
            coOrds->insert({
                matches[1].str(),
                {std::atoi(x.c_str()), std::atoi(y.c_str())}
            });
        }
    }
}

CoOrdinates findCoOrds(const std::string& target, Instructions& instructions, std::map<std::string, CoOrdinates>* coOrds, std::set<std::string>& resolving) {
    if(coOrds->count(target)) {
        return coOrds->at(target);
    }
    if (!resolving.insert(target).second) {
        return {-1,-1};
    }
    // Remove this name from the active path on every return.
    struct ResolveGuard {
        std::set<std::string>& names;
        const std::string& name;
        ~ResolveGuard() { names.erase(name); }
    } guard{resolving, target};
    Instructions inst = instructions;
    for(std::string instruction : inst) {
        std::smatch matches;
        std::regex_search(instruction, matches, INSTRUCTION);
        if(matches[0] == target) {
            std::smatch matches;
            std::vector<std::string>::iterator position = std::find(inst.begin(), inst.end(), instruction);
            inst.erase(position);
            if(std::regex_search(instruction, matches, IS_AT)) {
                std::string x = matches[3];
                std::string y = matches[4];
                coOrds->insert({target, {std::atoi(x.c_str()), std::atoi(y.c_str())}});
                return {std::atoi(x.c_str()), std::atoi(y.c_str())};
            } else if (std::regex_search(instruction, matches, IS_BETWEEN)) {
                CoOrdinates firstHalf = findCoOrds(matches[2], inst, coOrds, resolving);
                if (firstHalf.first == -1) {
                    resolving.erase(target);
                    return findCoOrds(target, inst, coOrds, resolving);
                }
                CoOrdinates secondHalf = findCoOrds(matches[3], inst, coOrds, resolving);
                if (secondHalf.first == -1) {
                    resolving.erase(target);
                    return findCoOrds(target, inst, coOrds, resolving);
                }
                coOrds->insert({target, {((firstHalf.first+secondHalf.first)/2), ((firstHalf.second+secondHalf.second)/2)}});
                return {((firstHalf.first+secondHalf.first)/2), ((firstHalf.second+secondHalf.second)/2)};
            } else if (std::regex_search(instruction, matches, IS_FROM)) {
                CoOrdinates from = findCoOrds(matches[5], inst, coOrds, resolving);
                if (from.first == -1) {
                    resolving.erase(target);
                    return findCoOrds(target, inst, coOrds, resolving);
                }
                std::string x = matches[3];
                std::string y = matches[4];
                coOrds->insert({target, {applyDiff(from.first, x), applyDiff(from.second, y)}});
                return {applyDiff(from.first, x), applyDiff(from.second, y)};
            } else if (std::regex_search(instruction, matches, IS_2A)) {
                CoOrdinates firstHalf = findCoOrds(matches[2], inst, coOrds, resolving);
                if (firstHalf.first == -1) {
                    resolving.erase(target);
                    return findCoOrds(target, inst, coOrds, resolving);
                }
                CoOrdinates secondHalf = findCoOrds(matches[3], inst, coOrds, resolving);
                if (secondHalf.first == -1) {
                    resolving.erase(target);
                    return findCoOrds(target, inst, coOrds, resolving);
                }
                coOrds->insert({target, {(2 * firstHalf.first) - secondHalf.first, (2 * firstHalf.second) - secondHalf.second}});
                return {(2 * firstHalf.first) - secondHalf.first, (2 * firstHalf.second) - secondHalf.second};
            }
        }
    }
    return {-1,-1};
}

int main(int argc, char** argv) {
    Instructions instructions = readFileToStringVector("resources/actual.txt");
    std::map<std::string, CoOrdinates> coOrds;
    instructions = simplifyInstructions(instructions);
    instructions = normaliseInstructions(instructions);
    instructions = addMidpointOffsets(instructions);
    getKnownInstructions(instructions, &coOrds);

    std::set<std::string> resolving;
    CoOrdinates shovel = findCoOrds("SHOVEL", instructions, &coOrds, resolving);
    CoOrdinates x = findCoOrds("X", instructions, &coOrds, resolving);

    std::cout << "Part1: (" << shovel.first << "," << shovel.second << ")\n";
    std::cout << "Part2: (" << x.first << "," << x.second << ")\n";
    
    return 0;
}