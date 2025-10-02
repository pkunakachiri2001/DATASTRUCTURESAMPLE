#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "queue.h"
#include "logistics.h"
#include "warehouse.h"

static Inventory g_inventory;
static int g_initialized = 0;

char inventory_buffer[2048] = "";

void ensure_inventory(void) {
    if (!g_initialized) {
        initStack(&g_inventory.bucketStack);
        initStack(&g_inventory.mugStack);
        g_inventory.nextProductId = 1;
        g_initialized = 1;
    }
}

int stack_count(const Stack* s) {
    int count = 0;
    const ProductNode* current = s ? s->top : NULL;
    while (current) {
        count++;
        current = current->next;
    }
    return count;
}

Stack* stack_for_product(const char* productName) {
    if (!productName) return NULL;
    ensure_inventory();
    if (_stricmp(productName, "Bucket") == 0) return &g_inventory.bucketStack;
    if (_stricmp(productName, "Mug") == 0) return &g_inventory.mugStack;
    return NULL;
}

EXPORT int has_stock(const char* productName) {
    Stack* s = stack_for_product(productName);
    return s && !stack_is_empty(s);
}

Inventory* get_inventory(void) {
    ensure_inventory();
    return &g_inventory;
}

EXPORT void restockInventory(const char* productName, int quantity) {
    if (!productName || quantity <= 0) {
        printf("Invalid restock request.\n");
        return;
    }
    
    Stack* target = stack_for_product(productName);
    if (!target) {
        printf("Unknown product: %s\n", productName);
        return;
    }
    
    for (int i = 0; i < quantity; ++i) {
        ProductNode* n = (ProductNode*)malloc(sizeof(ProductNode));
        if (!n) { 
            printf("Memory allocation failed while restocking.\n"); 
            break; 
        }
        
        n->productID = g_inventory.nextProductId++;
        strncpy(n->productName, productName, sizeof(n->productName) - 1);
        n->productName[sizeof(n->productName) - 1] = '\0';
        n->next = NULL;
        push(target, n);
    }
    
    printf("Restocked %d of %s.\n", quantity, productName);
}

EXPORT void viewInventory(void) {
    ensure_inventory();
    
    int bucketCount = stack_count(&g_inventory.bucketStack);
    int mugCount = stack_count(&g_inventory.mugStack);
    
    sprintf(inventory_buffer, "\n=== Inventory Levels ===\n");
    sprintf(inventory_buffer + strlen(inventory_buffer), "Bucket: %d\n", bucketCount);
    sprintf(inventory_buffer + strlen(inventory_buffer), "Mug   : %d\n", mugCount);
    sprintf(inventory_buffer + strlen(inventory_buffer), "Stacks (top->bottom):\n  Bucket: ");
    sprintf(inventory_buffer + strlen(inventory_buffer), "[%d items]\n", bucketCount);
    sprintf(inventory_buffer + strlen(inventory_buffer), "  Mug   : [%d items]\n", mugCount);
    sprintf(inventory_buffer + strlen(inventory_buffer), "=======================\n\n");
}

int processOrders(Queue* ordersQueue, Stack* shipmentStack) {
    if (!ordersQueue || !shipmentStack) return 0;
    int processed = 0;
    OrderNode* order;
    while ((order = dequeue(ordersQueue)) != NULL) {
        printf("Processing order #%d: %s x %d\n", order->orderID, order->productName, order->quantity);
        Stack* invStack = stack_for_product(order->productName);
        if (!invStack) {
            printf("  Unknown product; skipping.\n");
            free(order);
            continue;
        }
        int fulfilled = 0;
        for (int i = 0; i < order->quantity; ++i) {
            ProductNode* item = pop(invStack);
            if (!item) {
                printf("  Out of stock after fulfilling %d.\n", fulfilled);
                break;
            }
            // Push item to shipment stack
            push(shipmentStack, item);
            ++fulfilled;
        }
        printf("  Fulfilled: %d / %d\n", fulfilled, order->quantity);
        ++processed;
        free(order);
    }
    return processed;
}

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

EXPORT int processOrders_export(void) {
    return processOrders(get_orders_queue(), get_shipment_stack());
}

EXPORT const char* get_inventory_buffer() {
    return inventory_buffer;
}
