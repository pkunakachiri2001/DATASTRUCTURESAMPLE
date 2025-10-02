#ifndef STACK_H
#define STACK_H

#include <stdio.h>

// Product node used directly as the linked-list node for stacks
typedef struct ProductNode {
    int productID;
    char productName[32];
    struct ProductNode* next;
} ProductNode;

// Stack implemented using singly linked list of ProductNode
typedef struct Stack {
    ProductNode* top;
} Stack;

// Initialize a stack
void initStack(Stack* s);

// Push a product node onto the stack (LIFO)
void push(Stack* s, ProductNode* node);

// Pop a product node from the stack; returns NULL if empty
ProductNode* pop(Stack* s);

// Check whether the stack is empty (1 = empty, 0 = not empty)
int stack_is_empty(const Stack* s);

// Print the stack contents from top to bottom
void printStack(const Stack* s);

#endif // STACK_H