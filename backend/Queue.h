// Queue.h  -  FIFO Queue (built with linked nodes) for the doctor's waiting line
//            First patient to arrive is the first one to be treated.
#ifndef QUEUE_H
#define QUEUE_H

#include "Patient.h"

struct QueueNode {
    Patient* data;
    QueueNode* next;
    QueueNode(Patient* p) { data = p; next = nullptr; }
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    Queue() { front = rear = nullptr; count = 0; }

    bool isEmpty() { return front == nullptr; }
    int size() { return count; }

    // Add to the REAR  -  O(1)
    void enqueue(Patient* p) {
        QueueNode* node = new QueueNode(p);
        if (rear == nullptr) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        count++;
    }

    // Remove from the FRONT  -  O(1)
    Patient* dequeue() {
        if (isEmpty()) return nullptr;
        QueueNode* temp = front;
        Patient* p = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
        return p;
    }

    Patient* peek() { return isEmpty() ? nullptr : front->data; }

    string toJSON() {
        string json = "[";
        QueueNode* cur = front;
        while (cur != nullptr) {
            json += cur->data->toJSON();
            if (cur->next != nullptr) json += ",";
            cur = cur->next;
        }
        return json + "]";
    }

    ~Queue() { while (!isEmpty()) dequeue(); }   // patients are owned by the LinkedList
};

#endif
