#include <stdio.h>
#include <stdlib.h>

// Structure for a node
struct Node {
    int data;
    struct Node* next;
};

struct Node* last = NULL; // Points to the last node of the circular list

// Function to insert a node at the beginning
void insertAtBeginning(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;

    if (last == NULL) {
        // List is empty, so new node will point to itself
        last = newNode;
        last->next = last;
    } else {
        // Insert after last and before first node
        newNode->next = last->next;
        last->next = newNode;
    }

    printf("Node inserted at the beginning successfully!\n");
}

// Function to delete a node from the end
void deleteFromEnd() {
    if (last == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    struct Node *temp = last->next;  // first node
    struct Node *prev = NULL;

    // If there is only one node
    if (last->next == last) {
        free(last);
        last = NULL;
        printf("Last node deleted successfully!\n");
        return;
    }

    // Traverse to the node before last
    while (temp->next != last->next) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = last->next; // connect previous node to first node
    free(temp);
    last = prev;
    printf("Node deleted from the end successfully!\n");
}

// Function to display the circular linked list
void display() {
    if (last == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = last->next; // Start from first node
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != last->next);
    printf("(back to start)\n");
}

// Main function with menu
int main() {
    int choice, data;

    while (1) {
        printf("\n----- MENU -----\n");
        printf("1. Insert at Beginning\n");
        printf("2. Delete from End\n");
        printf("3. Display List\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter data: ");
            scanf("%d", &data);
            insertAtBeginning(data);
            break;

        case 2:
            deleteFromEnd();
            break;

        case 3:
            display();
            break;

        case 4:
            printf("Exiting program.\n");
            exit(0);

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
