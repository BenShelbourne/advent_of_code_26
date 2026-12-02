#include "../common/utils.cpp"
#include "../common/linkedList.h"

int main(int argc, char** argv) {
    std::vector<char> program = readFileToCharVector("resources/actual.txt");
    int part1 = 0;
    int part2 = 0;

    Node<char> red = Node<char>('r');
    Node<char> orange = Node<char>('o');
    Node<char> yellow = Node<char>('y');
    Node<char> green = Node<char>('g');
    Node<char> blue = Node<char>('b');
    Node<char> violet = Node<char>('v');

    CircularLinkedList<char> waypoints = CircularLinkedList<char>(red);
    waypoints.addNode(orange);
    waypoints.addNode(yellow);
    waypoints.addNode(green);
    waypoints.addNode(blue);
    waypoints.addNode(violet);

    for (size_t i = 0; i < program.size(); i++) {
        part1 += waypoints.distanceToNode(program[i]);
    }

    // rewrite program
    std::vector<char> rewritten = std::vector<char>();
    std::vector<char> searchOrder {'r', 'v', 'b', 'g', 'y', 'o'};
    for (size_t i = 0; i < searchOrder.size(); i++) {
        for (size_t j = 0; j < program.size(); j++) {
            if (program[j] == searchOrder[i]) {
                rewritten.push_back(program[j]);
            }
        }
    }
    //reset waypoints
    waypoints.reset();

    for (size_t i = 0; i < rewritten.size(); i++) {
        part2 += waypoints.distanceToNode(rewritten[i]);
    }

    std::cout << "Part1: " << part1 << "\n";
    std::cout << "Part2: " << part2 << "\n";
    return 0; 
}