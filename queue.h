#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>

// Order node for queue
typedef struct OrderNode {
    int orderID;
    char productName[32];
    int quantity;
    struct OrderNode* next;
} OrderNode;

// Queue implemented using singly linked list
typedef struct Queue {
    OrderNode* front;
    OrderNode* rear;
} Queue;

// Initialize a queue
void initQueue(Queue* q);

// Enqueue an order node at the rear (FIFO)
void enqueue(Queue* q, OrderNode* node);

// Dequeue an order node from the front; returns NULL if empty
OrderNode* dequeue(Queue* q);

// Check whether the queue is empty (1 = empty, 0 = not empty)
int queue_is_empty(const Queue* q);

// Print the queue contents from front to rear
void printQueue(const Queue* q);

#endif // QUEUE_H