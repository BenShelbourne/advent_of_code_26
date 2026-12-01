#include <algorithm>
#include "../common/utils.cpp"



int main(int argc, char** argv) {
    std::vector<int> contents = readFileToNumberVector("resources/actual.txt");
    std::vector<std::pair<size_t, int>> countMap;

    sort(contents.begin(), contents.end());

    // find top 3 most occurring numbers
    for (size_t i = 0; i < contents.size(); i++) {
        int currentValue = contents[i];
        size_t startIdx = i;
        size_t endIdx = findFinalIndex(contents, currentValue, startIdx);
        size_t count = endIdx - startIdx;
        if (startIdx != 0 ){
            count += 1;
        }
        countMap.push_back(std::pair<size_t, int>(count, currentValue));
        i = endIdx;
    }

    // multiply them together
    sort(countMap.begin(), countMap.end());
    std::pair<size_t, int> largest = countMap.back();
    countMap.pop_back();
    std::pair<size_t, int> second = countMap.back();
    countMap.pop_back();
    std::pair<size_t, int> third = countMap.back();

    std::pair<size_t, int> smallest = countMap.at(0);
    std::pair<size_t, int> secondSmallest = countMap.at(1);
    std::pair<size_t, int> thirdSmallest = countMap.at(2);

    std::cout << "Part 1: " << (largest.second * second.second * third.second) << "\n";
    std::cout << "Part 2: " << (smallest.second * secondSmallest.second * thirdSmallest.second) << "\n";

    return 0;
}