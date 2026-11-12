#ifndef SMO_QUEUE_H
#define SMO_QUEUE_H

#include "Node.h"
#include <cstddef>
#include <stdexcept>

class QueueException : public std::exception {
    public:
    const char* what() const noexcept override {
        return "Очередь пуста";
    }
};

class Queue {
private:
    Node* m_head;
    Node* m_tail;
    size_t m_size;

public:
    Queue();
    ~Queue();

    void push(const Request& req);
    void pop();
    void clear();

    const Request& front() const;

    bool isEmpty() const;
    size_t getSize() const;

    Queue (const Queue&) = delete;
    Queue& operator= (const Queue&) = delete;
};

#endif //SMO_QUEUE_H