// Stack.h  -  LIFO Stack (built with linked nodes) for the treatment history.
//            The most recently treated patient is on top.
#ifndef STACK_H
#define STACK_H

#include "Patient.h"

struct StackNode {
    Patient* data;
    StackNode* next;
    StackNode(Patient* p) { data = p; next = nullptr; }
};

class Stack {
private:
    StackNode* top;
    int count;

public:
    Stack() { top = nullptr; count = 0; }

    bool isEmpty() { return top == nullptr; }
    int size() { return count; }

    // Put on top  -  O(1)
    void push(Patient* p) {
        StackNode* node = new StackNode(p);
        node->next = top;
        top = node;
        count++;
    }

    // Take from top  -  O(1)
    Patient* pop() {
        if (isEmpty()) return nullptr;
        StackNode* temp = top;
        Patient* p = temp->data;
        top = top->next;
        delete temp;
        count--;
        return p;
    }

    // Top to bottom = newest to oldest
    string toJSON() {
        string json = "[";
        StackNode* cur = top;
        while (cur != nullptr) {
            json += cur->data->toJSON();
            if (cur->next != nullptr) json += ",";
            cur = cur->next;
        }
        return json + "]";
    }

    ~Stack() { while (!isEmpty()) pop(); }
};

#endif
