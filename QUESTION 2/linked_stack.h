#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include <iostream>
#include <stdexcept>

// memory test to prove nothing leaks.
inline int liveNodes = 0;

// last in, first out
template <class T>
class Stack {
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) { liveNodes++; }
        ~Node() { liveNodes--; }
    };
    Node* head;      // the top of the stack
    int count;

    // Recursive helpe
    static void printFrom(Node* p, std::ostream& os) {
        if (p == nullptr) return;
        printFrom(p->next, os);
        os << p->data << " ";
    }

public:
    Stack() : head(nullptr), count(0) {}

    ~Stack() {                       // free every node
        while (head != nullptr) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    }

    Stack(const Stack&) = delete;            // stops accidental double-free
    Stack& operator=(const Stack&) = delete;

    void push(const T& x) {
        head = new Node(x, head);
        count++;
    }

    T pop() {
        if (head == nullptr) throw std::runtime_error("Boot is empty: nothing to unload");
        Node* old = head;
        T value = old->data;
        head = head->next;
        delete old;
        count--;
        return value;
    }

    T& top() {
        if (head == nullptr) throw std::runtime_error("Boot is empty");
        return head->data;
    }

    int  size()  const { return count; }
    bool empty() const { return count == 0; }

    // Print bottom to top without removing anything
    void printBottomToTop(std::ostream& os = std::cout) const { printFrom(head, os); }
};

#endif
