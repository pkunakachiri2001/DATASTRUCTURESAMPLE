#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "logistics.h"
#include "warehouse.h"

static Queue g_orders;
static Stack g_shipment;
static int g_logistics_initialized = 0;
static int g_nextOrderId = 1;

static void ensure_logistics() {
    if (!g_logistics_initialized) {
        initQueue(&g_orders);
        initStack(&g_shipment);
        g_logistics_initialized = 1;
    }
}

Queue* get_orders_queue() {
    ensure_logistics();
    return &g_orders;
}

Stack* get_shipment_stack() {
    ensure_logistics();
    return &g_shipment;
}

EXPORT int placeOrder(const char* productName, int quantity) {
    if (!productName || quantity <= 0) {
        printf("Invalid order.\n");
        return 1;
    }
    
    if (!has_stock(productName)) {
        printf("Stack is empty for %s.\n", productName);
        return 1;
    }
    
    ensure_logistics();
    
    OrderNode* n = (OrderNode*)malloc(sizeof(OrderNode));
    if (!n) { 
        printf("Memory allocation failed while placing order.\n"); 
        return 1;
    }
    
    n->orderID = g_nextOrderId++;
    strncpy(n->productName, productName, sizeof(n->productName) - 1);
    n->productName[sizeof(n->productName) - 1] = '\0';
    n->quantity = quantity;
    n->next = NULL;
    
    enqueue(&g_orders, n);
    printf("Placed order #%d: %s x %d\n", n->orderID, n->productName, n->quantity);
    return 0;
}

EXPORT int simulateShipment(void) {
    ensure_logistics();
    int shipped = 0;
    ProductNode* item;
    
    if (stack_is_empty(&g_shipment)) {
        printf("No items awaiting shipment.\n");
        return 0;
    }
    
    printf("Shipping items: ");
    while ((item = pop(&g_shipment)) != NULL) {
        printf("[%s #%d] ", item->productName, item->productID);
        free(item);
        ++shipped;
    }
    
    printf("\nTotal shipped: %d\n", shipped);
    return shipped;
}
