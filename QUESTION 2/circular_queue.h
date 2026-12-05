#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include <stdexcept>

// first in, first out, fixed capacity
template <class T>
class Queue {
    T* data;
    int capacity, head, tail, count;

public:
    explicit Queue(int cap) : capacity(cap), head(0), tail(0), count(0) {
        if (cap <= 0) throw std::invalid_argument("Capacity must be positive");
        data = new T[capacity];
    }
    ~Queue() { delete[] data; }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool empty() const { return count == 0; }
    bool full()  const { return count == capacity; }
    int  size()  const { return count; }

    bool enqueue(const T& x) {
        if (full()) return false;            // refuse bus is full
        data[tail] = x;
        tail = (tail + 1) % capacity;        // wrap around
        count++;
        return true;
    }

    T dequeue() {
        if (empty()) throw std::runtime_error("Line is empty");
        T value = data[head];
        head = (head + 1) % capacity;        // wrap around
        count--;
        return value;
    }
};

#endif
