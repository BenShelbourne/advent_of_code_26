#include "../common/utils.cpp"
#include "../common/linkedList.h"

int main(int argc, char** argv) {
    std::vector<char> program = readFileToCharVector("resources/actual.txt");
    int result = 0;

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
        result += waypoints.distanceToNode(program[i]);
    }

    // rewrite program

    std::cout << "Part1: " << result << "\n";
    return 0; 
}