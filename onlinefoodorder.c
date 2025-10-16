#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==============================
// STRUCTURE DEFINITIONS
// ==============================
struct Order {
    int order_id;
    char customer_name[50];
    char food_item[50];
    float amount;
    struct Order *next;
};

// Global Pointers for Queue (Pending Orders)
struct Order *front = NULL;
struct Order *rear = NULL;

// Global Pointer for Linked List (Order History)
struct Order *history_head = NULL;

int orderCounter = 1000; // To generate unique order IDs

// ==============================
// FUNCTION DECLARATIONS
// ==============================
void enqueueOrder();
void dequeueOrder();
void displayPendingOrders();
void displayOrderHistory();
void searchOrderHistory();
void cancelOrder();
void addToHistory(struct Order *completedOrder);

// ==============================
// FUNCTION DEFINITIONS
// ==============================

// 1. Add a new order to the pending queue
void enqueueOrder() {
    struct Order *newOrder = (struct Order*)malloc(sizeof(struct Order));
    if (!newOrder) {
        printf("\nMemory allocation failed!\n");
        return;
    }

    orderCounter++;
    newOrder->order_id = orderCounter;
    printf("\nEnter customer name: ");
    scanf(" %[^\n]", newOrder->customer_name);
    printf("Enter food item: ");
    scanf(" %[^\n]", newOrder->food_item);
    printf("Enter amount: ");
    scanf("%f", &newOrder->amount);
    newOrder->next = NULL;

    if (rear == NULL) { // Empty queue
        front = rear = newOrder;
    } else {
        rear->next = newOrder;
        rear = newOrder;
    }

    printf("\nOrder placed successfully! Order ID: %d\n", newOrder->order_id);
}

// 2. Process and deliver the oldest order (move from queue to history)
void dequeueOrder() {
    if (front == NULL) {
        printf("\nNo pending orders to process!\n");
        return;
    }

    struct Order *temp = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    printf("\nProcessing Order ID: %d\n", temp->order_id);
    printf("Delivered to: %s\n", temp->customer_name);
    printf("Item: %s | Amount: ?%.2f\n", temp->food_item, temp->amount);

    addToHistory(temp); // Move to history
    free(temp);

    printf("\nOrder delivered and added to history.\n");
}

// 3. Display all pending orders
void displayPendingOrders() {
    if (front == NULL) {
        printf("\nNo pending orders!\n");
        return;
    }

    printf("\n=== Pending Orders ===\n");
    struct Order *temp = front;
    while (temp != NULL) {
        printf("Order ID: %d | Customer: %s | Item: %s | Amount: ?%.2f\n",
               temp->order_id, temp->customer_name, temp->food_item, temp->amount);
        temp = temp->next;
    }
}

// 4. Add completed order to history linked list
void addToHistory(struct Order *completedOrder) {
    struct Order *newHistoryNode = (struct Order*)malloc(sizeof(struct Order));
    if (!newHistoryNode) {
        printf("\nMemory allocation failed for history!\n");
        return;
    }

    // Copy data
    newHistoryNode->order_id = completedOrder->order_id;
    strcpy(newHistoryNode->customer_name, completedOrder->customer_name);
    strcpy(newHistoryNode->food_item, completedOrder->food_item);
    newHistoryNode->amount = completedOrder->amount;
    newHistoryNode->next = NULL;

    // Insert at end of linked list
    if (history_head == NULL) {
        history_head = newHistoryNode;
    } else {
        struct Order *temp = history_head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newHistoryNode;
    }
}

// 5. Display completed (delivered) order history
void displayOrderHistory() {
    if (history_head == NULL) {
        printf("\nNo completed orders in history!\n");
        return;
    }

    printf("\n=== Delivered Order History ===\n");
    struct Order *temp = history_head;
    while (temp != NULL) {
        printf("Order ID: %d | Customer: %s | Item: %s | Amount: ?%.2f\n",
               temp->order_id, temp->customer_name, temp->food_item, temp->amount);
        temp = temp->next;
    }
}

// 6. Search for an order in history
void searchOrderHistory() {
    if (history_head == NULL) {
        printf("\nNo records in order history!\n");
        return;
    }

    int searchID;
    char searchName[50];
    int choice, found = 0;

    printf("\nSearch by:\n1. Order ID\n2. Customer Name\nEnter choice: ");
    scanf("%d", &choice);

    struct Order *temp = history_head;

    if (choice == 1) {
        printf("Enter Order ID: ");
        scanf("%d", &searchID);
        while (temp != NULL) {
            if (temp->order_id == searchID) {
                printf("\nFound in History:\nOrder ID: %d | Customer: %s | Item: %s | Amount: ?%.2f\n",
                       temp->order_id, temp->customer_name, temp->food_item, temp->amount);
                found = 1;
                break;
            }
            temp = temp->next;
        }
    } else if (choice == 2) {
        printf("Enter Customer Name: ");
        scanf(" %[^\n]", searchName);
        while (temp != NULL) {
            if (strcasecmp(temp->customer_name, searchName) == 0) {
                printf("\nFound in History:\nOrder ID: %d | Customer: %s | Item: %s | Amount: ?%.2f\n",
                       temp->order_id, temp->customer_name, temp->food_item, temp->amount);
                found = 1;
            }
            temp = temp->next;
        }
    } else {
        printf("\nInvalid choice!\n");
        return;
    }

    if (!found)
        printf("\nNo matching record found.\n");
}

// 7. Cancel an order (remove from pending queue)
void cancelOrder() {
    if (front == NULL) {
        printf("\nNo pending orders to cancel!\n");
        return;
    }

    int cancelID;
    printf("\nEnter Order ID to cancel: ");
    scanf("%d", &cancelID);

    struct Order *temp = front, *prev = NULL;

    while (temp != NULL) {
        if (temp->order_id == cancelID) {
            if (prev == NULL) { // First node
                front = temp->next;
                if (front == NULL)
                    rear = NULL;
            } else {
                prev->next = temp->next;
                if (temp == rear)
                    rear = prev;
            }

            printf("\nOrder ID %d canceled successfully!\n", cancelID);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("\nOrder ID %d not found in pending orders.\n", cancelID);
}

// ==============================
// MAIN FUNCTION
// ==============================
int main() {
    int choice;

    do {
        printf("\n===== ONLINE FOOD ORDER SYSTEM =====\n");
        printf("1. Place New Order\n");
        printf("2. Process Next Order\n");
        printf("3. View Pending Orders\n");
        printf("4. View Delivered Order History\n");
        printf("5. Search Order in History\n");
        printf("6. Cancel Pending Order\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: enqueueOrder(); 
					break;
            case 2: dequeueOrder(); 
					break;
            case 3: displayPendingOrders(); 
					break;
            case 4: displayOrderHistory(); 
					break;
            case 5: searchOrderHistory(); 
					break;
            case 6: cancelOrder(); 
					break;
            case 7: printf("\nExiting... Thank you!\n"); 
					break;
            default: 
					printf("\nInvalid choice! Try again.\n");
        }
    } while (choice != 7);

    return 0;
}
