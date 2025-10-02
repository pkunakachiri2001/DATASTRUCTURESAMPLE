#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

void initQueue(Queue* q) {
    if (!q) return;
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(Queue* q, OrderNode* node) {
    if (!q || !node) return;
    
    node->next = NULL;
    
    if (!q->rear) {
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}

OrderNode* dequeue(Queue* q) {
    if (!q || !q->front) return NULL;
    
    OrderNode* n = q->front;
    q->front = q->front->next;
    
    if (!q->front) q->rear = NULL;
    
    n->next = NULL;
    return n;
}

int queue_is_empty(const Queue* q) {
    return (!q || q->front == NULL);
}

void printQueue(const Queue* q) {
    if (!q) {
        printf("(null queue)\n");
        return;
    }
    
    const OrderNode* cur = q->front;
    if (!cur) {
        printf("[empty]\n");
        return;
    }
    
    while (cur) {
        printf("{orderID:%d, product:%s, qty:%d}", cur->orderID, cur->productName, cur->quantity);
        cur = cur->next;
        if (cur) printf(" -> ");
    }
    printf("\n");
}
