template<class T>
class Node {
    T data;
    Node* next;

public:
    Node(T d) : data(d), next(nullptr) {};
    void setNext(Node<T>* n) { next = n; };
    Node<T>* getNext() { return next; };
    T getData() { return data; };
    ~Node() = default;
};

template<class T>
class CircularLinkedList {
    Node<T> head;
    Node<T>* curr;

public:
    CircularLinkedList<T>(Node<T> h) : head(h), curr(&head) {};
    void addNode(Node<T>& newNode);
    int distanceToNode(T target);
    void reset() { curr = &head; };
    ~CircularLinkedList() = default;

};


template<class T>
void CircularLinkedList<T>::addNode(Node<T>& newNode) {
    Node<T>* current = head.getNext();
    // add second
    if (current == nullptr) {
        head.setNext(&newNode);
        newNode.setNext(&head);
    } else {
        // add any more
        while(current->getNext() != &head) {
            current = current->getNext();
        }
        current->setNext(&newNode);
        newNode.setNext(&head);
    }
}

template<class T>
int CircularLinkedList<T>::distanceToNode(T target) {
    if (curr->getData() == target) {
        return 6;
    } else {
        int count = 0;
        while(curr->getData() != target) {
            curr = curr->getNext();
            count++;
        }
        return count;
    }
}