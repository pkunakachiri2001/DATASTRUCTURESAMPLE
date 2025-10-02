#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"
#include "queue.h"
#include "warehouse.h"
#include "logistics.h"

static void flush_input() {
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
}

static void menu() {
    printf("\n=== Supply Chain Management System ===\n");
    printf("1. Restock inventory\n");
    printf("2. View inventory\n");
    printf("3. Place order\n");
    printf("4. Process orders\n");
    printf("5. Simulate shipment\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main(void) {
    (void)get_inventory();
    (void)get_orders_queue();
    (void)get_shipment_stack();

    int choice = 0;
    char product[32];
    int qty = 0;

    printf("Welcome! Sample SKUs available: 'Bucket' and 'Mug'.\n");
    
    for (;;) {
        menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            flush_input();
            continue;
        }
        
        flush_input();

        switch (choice) {
            case 1:
                printf("Enter product name (Bucket/Mug): ");
                if (scanf("%31s", product) != 1) { printf("Bad input.\n"); flush_input(); break; }
                printf("Enter quantity: ");
                if (scanf("%d", &qty) != 1) { printf("Bad input.\n"); flush_input(); break; }
                flush_input();
                restockInventory(product, qty);
                break;
            case 2:
                viewInventory();
                break;
            case 3:
                printf("Enter product name (Bucket/Mug): ");
                if (scanf("%31s", product) != 1) { printf("Bad input.\n"); flush_input(); break; }
                printf("Enter quantity: ");
                if (scanf("%d", &qty) != 1) { printf("Bad input.\n"); flush_input(); break; }
                flush_input();
                placeOrder(product, qty);
                break;
            case 4: {
                int processed = processOrders(get_orders_queue(), get_shipment_stack());
                printf("Orders processed: %d\n", processed);
                break;
            }
            case 5: {
                simulateShipment();
                break;
            }
            case 6:
                printf("Exiting. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option.\n");
        }
    }
    return 0;
}
