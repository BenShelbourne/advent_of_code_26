#include <string>
#include <fstream>
#include <iostream>

std::vector<int> readFileToNumberVector(const char* filename) {
    std::ifstream file(filename);
    std::vector<int> content;

    if (file.is_open()) {
        std::string line;

        while(getline(file, line)) {
            content.push_back(std::stoi(line));
        }
        

        file.close();
    } else {
        std::cout << "Unable to open file\n";
    }

    return content;
}

std::vector<char> readFileToCharVector(const char* filename) {
    std::ifstream file(filename);
    std::vector<char> content;

    if (file.is_open()) {
        std::string line;

        while(getline(file, line)) {
            for(size_t i = 0; i < line.size(); i++) {
                content.push_back(line[i]);
            }
        }
        

        file.close();
    } else {
        std::cout << "Unable to open file\n";
    }

    return content;
}

// assumes vector has been sorted 
size_t findFinalIndex(std::vector<int> vec, int target, size_t start) {
    for (size_t i = start; i < vec.size(); i++) {
        if(vec[i] != target) {
            return i - 1;
        }
    }
    return vec.size() - 1;
}

std::vector<std::vector<char>> readFileToCharVectorLines(const char* filename) {
    std::ifstream file(filename);
    std::vector<std::vector<char>> content;

    if (file.is_open()) {
        std::string line;

        while(getline(file, line)) {
            std::vector<char> row;
            for(size_t i = 0; i < line.size(); i++) {
                row.push_back(line[i]);
            }
            content.push_back(row);
        }
        

        file.close();
    } else {
        std::cout << "Unable to open file\n";
    }

    return content;
}

std::vector<std::string> readFileToStringVector(const char* filename, char delimeter = '\n') {
    std::ifstream file(filename);
    std::vector<std::string> content;
    if (file.is_open()) {
        std::string line;
        while(getline(file, line, delimeter)) {
            content.push_back(line);
        }
    }
    return content;
}