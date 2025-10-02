#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include "stack.h"
#include "queue.h"
#include "logistics.h"

// Global inventory for two SKUs using stacks (LIFO)
typedef struct Inventory {
    Stack bucketStack;
    Stack mugStack;
    int nextProductId;
} Inventory;

// Access a singleton-like inventory state
Inventory* get_inventory();

// Restock inventory for a product by pushing 'quantity' items to its stack
EXPORT void restockInventory(const char* productName, int quantity);

// View inventory: prints current stock levels and optionally their stacks
EXPORT void viewInventory(void);

// Check if a product has stock
EXPORT int has_stock(const char* productName);

// Process pending orders by dequeuing and fulfilling using inventory stacks
// Returns number of orders processed
int processOrders(Queue* ordersQueue, Stack* shipmentStack);


#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

// DLL export wrapper for Python integration
EXPORT int processOrders_export();

// Buffer for inventory output
extern char inventory_buffer[2048];

// Get the inventory buffer
EXPORT const char* get_inventory_buffer();

#endif // WAREHOUSE_H