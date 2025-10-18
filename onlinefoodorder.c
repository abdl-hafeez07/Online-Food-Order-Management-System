#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ==============================
// STRUCTURE DEFINITIONS
// ==============================
struct Order {
    int order_id;
    char customer_name[50];
    char food_item[50];
    float amount;
    char timestamp[30];
    struct Order *next;
};

// Global Pointers for Queue (Pending Orders)
struct Order *front = NULL;
struct Order *rear = NULL;

// Global Pointer for Linked List (Order History)
struct Order *history_head = NULL;

int orderCounter = 1000; // To generate unique order IDs

#define HISTORY_FILE "order_history.txt"
#define max 100;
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
void saveOrderHistory();
void loadOrderHistory();
void toTitleCase(char *str);
void clearInputBuffer();

// ==============================
// FUNCTION DEFINITIONS
// ==============================

// Utility: convert a string to Title Case (first letter uppercase, rest lowercase)
void toTitleCase(char *str) {
    if (str[0] >= 'a' && str[0] <= 'z')
        str[0] -= 'a' - 'A'; // Convert first letter to uppercase
    for (int i = 1; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 'a' - 'A'; // Convert rest to lowercase
    }
}

// Utility: clear input buffer after scanf
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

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
    toTitleCase(newOrder->customer_name);
    clearInputBuffer();

    printf("Enter food item: ");
    scanf(" %[^\n]", newOrder->food_item);
    clearInputBuffer();

    printf("Enter amount: ");
    scanf("%f", &newOrder->amount);
    clearInputBuffer();

    newOrder->next = NULL;

    // Add timestamp
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(newOrder->timestamp, sizeof(newOrder->timestamp), "%Y-%m-%d %H:%M:%S", t);

    if (rear == NULL) {
        front = rear = newOrder;
    } else {
        rear->next = newOrder;
        rear = newOrder;
    }

    printf("\nOrder placed successfully! Order ID: %d\n", newOrder->order_id);
}

void dequeueOrder() {
    if (front == NULL) {
        printf("\nNo pending orders to process!\n");
        return;
    }

    struct Order *temp = front;
    front = front->next;
    if (front == NULL) rear = NULL;

    printf("\nProcessing Order ID: %d\n", temp->order_id);
    printf("Delivered to: %s\n", temp->customer_name);
    printf("Item: %s | Amount: ?%.2f | Time: %s\n", temp->food_item, temp->amount, temp->timestamp);

    addToHistory(temp); // Move to history
    free(temp);

    printf("\nOrder delivered and added to history.\n");
}

void displayPendingOrders() {
    if (front == NULL) {
        printf("\nNo pending orders!\n");
        return;
    }

    printf("\n=== Pending Orders ===\n");
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    printf("| Order ID | Customer Name        | Food Item            | Amount   | Timestamp           |\n");
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    struct Order *temp = front;
    while (temp != NULL) {
        printf("| %-8d | %-20s | %-20s | %-8.2f | %-19s |\n",
               temp->order_id, temp->customer_name, temp->food_item, temp->amount, temp->timestamp);
        temp = temp->next;
    }
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
}

void addToHistory(struct Order *completedOrder) {
    struct Order *newHistoryNode = (struct Order*)malloc(sizeof(struct Order));
    if (!newHistoryNode) {
        printf("\nMemory allocation failed for history!\n");
        return;
    }

    newHistoryNode->order_id = completedOrder->order_id;
    strcpy(newHistoryNode->customer_name, completedOrder->customer_name);
    strcpy(newHistoryNode->food_item, completedOrder->food_item);
    newHistoryNode->amount = completedOrder->amount;
    strcpy(newHistoryNode->timestamp, completedOrder->timestamp);
    newHistoryNode->next = NULL;

    if (history_head == NULL) {
        history_head = newHistoryNode;
    } else {
        struct Order *temp = history_head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newHistoryNode;
    }
    saveOrderHistory();
}

void displayOrderHistory() {
    if (history_head == NULL) {
        printf("\nNo completed orders in history!\n");
        return;
    }

    printf("\n=== Delivered Order History ===\n");
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    printf("| Order ID | Customer Name        | Food Item            | Amount   | Timestamp           |\n");
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    struct Order *temp = history_head;
    while (temp != NULL) {
        printf("| %-8d | %-20s | %-20s | %-8.2f | %-19s |\n",
               temp->order_id, temp->customer_name, temp->food_item, temp->amount, temp->timestamp);
        temp = temp->next;
    }
    printf("+----------+----------------------+----------------------+----------+---------------------+\n");
}

void searchOrderHistory() {
    if (history_head == NULL) {
        printf("\nNo records in order history!\n");
        return;
    }

    int searchID;
    char searchName[50], input[32];
    int choice, found = 0;

    printf("\nSearch by:\n1. Order ID\n2. Customer Name\nEnter choice: ");
    if (fgets(input, sizeof(input), stdin) == NULL) return;
    if (sscanf(input, "%d", &choice) != 1) {
        printf("\nInvalid input! Please enter either 1 or 2.\n");
        return;
    }

    struct Order *temp = history_head;

    if (choice == 1) {
        printf("Enter Order ID: ");
        if (fgets(input, sizeof(input), stdin) == NULL) return;
        if (sscanf(input, "%d", &searchID) != 1) {
            printf("\nInvalid input! Please enter a valid Order ID.\n");
            return;
        }
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
        printf("| Order ID | Customer Name        | Food Item            | Amount   | Timestamp           |\n");
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
        while (temp != NULL) {
            if (temp->order_id == searchID) {
                printf("| %-8d | %-20s | %-20s | %-8.2f | %-19s |\n",
                       temp->order_id, temp->customer_name, temp->food_item, temp->amount, temp->timestamp);
                found = 1;
                break;
            }
            temp = temp->next;
        }
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    } else if (choice == 2) {
        printf("Enter Customer Name: ");
        if (fgets(input, sizeof(input), stdin) == NULL) return;
        sscanf(input, " %[^\n]", searchName);
        toTitleCase(searchName);
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
        printf("| Order ID | Customer Name        | Food Item            | Amount   | Timestamp           |\n");
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
        while (temp != NULL) {
            if (strcmp(temp->customer_name, searchName) == 0) {
                printf("| %-8d | %-20s | %-20s | %-8.2f | %-19s |\n",
                       temp->order_id, temp->customer_name, temp->food_item, temp->amount, temp->timestamp);
                found = 1;
            }
            temp = temp->next;
        }
        printf("+----------+----------------------+----------------------+----------+---------------------+\n");
    } else {
        printf("\nInvalid choice!\n");
        return;
    }

    if (!found)
        printf("\nNo matching record found.\n");
}

void cancelOrder() {
    if (front == NULL) {
        printf("\nNo pending orders to cancel!\n");
        return;
    }

    int cancelID;
    char input[32];

    printf("\nEnter Order ID to cancel: ");
    if (fgets(input, sizeof(input), stdin) == NULL) return;
    if (sscanf(input, "%d", &cancelID) != 1) {
        printf("\nInvalid input! Please enter a valid Order ID.\n");
        return;
    }

    struct Order *temp = front, *prev = NULL;

    while (temp != NULL) {
        if (temp->order_id == cancelID) {
            if (prev == NULL) {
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

// =======================
// Save and Load History
// =======================

void saveOrderHistory() {
    FILE *fp = fopen(HISTORY_FILE, "w");
    if (!fp) {
        printf("\nError saving order history!\n");
        return;
    }
    fprintf(fp, "+----------+----------------------+----------------------+----------+---------------------+\n");
    fprintf(fp, "| Order ID | Customer Name        | Food Item            | Amount   | Timestamp           |\n");
    fprintf(fp, "+----------+----------------------+----------------------+----------+---------------------+\n");
    struct Order *temp = history_head;
    while (temp != NULL) {
        fprintf(fp, "| %-8d | %-20s | %-20s | %-8.2f | %-19s |\n",
                temp->order_id, temp->customer_name,
                temp->food_item, temp->amount, temp->timestamp);
        temp = temp->next;
    }
    fprintf(fp, "+----------+----------------------+----------------------+----------+---------------------+\n");
    fclose(fp);
}

void loadOrderHistory() {
    FILE *fp = fopen(HISTORY_FILE, "r");
    if (!fp)
        return;
    char line[256];
    int row = 0, max_id = orderCounter;
    while (fgets(line, sizeof(line), fp)) {
        if (++row <= 3 || strstr(line, "+----------+")) continue;
        if (line[0] != '|') continue;

        struct Order *newHist = (struct Order *)malloc(sizeof(struct Order));
        if (!newHist) continue;

        sscanf(line, "| %d | %20[^|] | %20[^|] | %f | %19[^|] |",
               &newHist->order_id, newHist->customer_name,
               newHist->food_item, &newHist->amount, newHist->timestamp);

        for (int i = strlen(newHist->customer_name) - 1;
             i >= 0 && newHist->customer_name[i] == ' '; i--)
            newHist->customer_name[i] = 0;
        for (int i = strlen(newHist->food_item) - 1;
             i >= 0 && newHist->food_item[i] == ' '; i--)
            newHist->food_item[i] = 0;

        if (newHist->order_id > max_id)
            max_id = newHist->order_id;

        newHist->next = NULL;
        if (history_head == NULL)
            history_head = newHist;
        else {
            struct Order *curr = history_head;
            while (curr->next) curr = curr->next;
            curr->next = newHist;
        }
    }
    fclose(fp);
    orderCounter = max_id;
}

// ==============================
// MAIN FUNCTION
// ==============================
int main() {
    int choice;
    char input[16];
    loadOrderHistory();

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
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        if (sscanf(input, "%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number (1-7).\n");
            continue;
        }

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
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while (choice != 7);

    return 0;
}
