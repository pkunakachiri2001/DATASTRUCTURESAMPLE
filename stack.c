#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

void initStack(Stack* s) {
    if (!s) return;
    s->top = NULL;
}

void push(Stack* s, ProductNode* node) {
    if (!s || !node) return;
    node->next = s->top;
    s->top = node;
}

ProductNode* pop(Stack* s) {
    if (!s || !s->top) return NULL;
    ProductNode* n = s->top;
    s->top = s->top->next;
    n->next = NULL;
    return n;
}

int stack_is_empty(const Stack* s) {
    return (!s || s->top == NULL);
}

void printStack(const Stack* s) {
    if (!s) {
        printf("(null stack)\n");
        return;
    }
    
    const ProductNode* cur = s->top;
    if (!cur) {
        printf("[empty]\n");
        return;
    }
    
    while (cur) {
        printf("{id:%d, name:%s}", cur->productID, cur->productName);
        cur = cur->next;
        if (cur) printf(" -> ");
    }
    printf("\n");
}
