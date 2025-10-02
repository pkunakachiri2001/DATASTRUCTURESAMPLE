#ifndef LOGISTICS_H
#define LOGISTICS_H

#include "queue.h"
#include "stack.h"

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

// Global accessors for the system queues/stacks
Queue* get_orders_queue();
Stack* get_shipment_stack();

// Place an order into the orders queue
EXPORT int placeOrder(const char* productName, int quantity);

// Simulate shipment: pop all items from shipment stack to simulate delivery
// Returns number of items shipped
EXPORT int simulateShipment(void);

#endif // LOGISTICS_H