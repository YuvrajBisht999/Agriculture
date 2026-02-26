#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold crop details
typedef struct Crop {
    int id;
    char name[50];
    char type[30];
    float expected_yield;
} Crop;

// Node structure for the Linked List
typedef struct Node {
    Crop data;
    struct Node* next;
} Node;

// Function Prototypes
void addCrop(Node** head);
void displayCrops(Node* head);
void searchCrop(Node* head, int id);
void deleteList(Node** head);

int main() {
    Node* head = NULL;
    int choice;

    while (1) {
        printf("\n--- AGRICULTURE CROP DATABASE ---\n");
        printf("1. Add New Crop\n");
        printf("2. View All Crops\n");
        printf("3. Search by ID\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addCrop(&head); break;
            case 2: displayCrops(head); break;
            case 3: {
                int id;
                printf("Enter Crop ID to search: ");
                scanf("%d", &id);
                searchCrop(head, id);
                break;
            }
            case 4: 
                deleteList(&head);
                printf("System Terminated. Memory Freed.\n");
                exit(0);
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}

// Function to add a crop at the beginning of the list
void addCrop(Node** head) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Fatal: Memory allocation failed.\n");
        return;
    }

    printf("Enter Crop ID: ");
    scanf("%d", &newNode->data.id);
    printf("Enter Crop Name: ");
    scanf("%s", newNode->data.name);
    printf("Enter Crop Type: ");
    scanf("%s", newNode->data.type);
    printf("Enter Expected Yield (tons/hectare): ");
    scanf("%f", &newNode->data.expected_yield);

    newNode->next = *head;
    *head = newNode;
    printf("Crop record added successfully.\n");
}

// Function to display all crops
void displayCrops(Node* head) {
    if (head == NULL) {
        printf("\nDatabase is empty.\n");
        return;
    }

    Node* temp = head;
    printf("\nID\tName\t\tType\t\tYield\n");
    printf("--------------------------------------------------\n");
    while (temp != NULL) {
        printf("%d\t%s\t\t%s\t\t%.2f\n", 
                temp->data.id, temp->data.name, 
                temp->data.type, temp->data.expected_yield);
        temp = temp->next;
    }
}

// Function to search for a specific crop
void searchCrop(Node* head, int id) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data.id == id) {
            printf("\nRecord Found:\n");
            printf("Name: %s\nType: %s\nYield: %.2f\n", 
                    temp->data.name, temp->data.type, temp->data.expected_yield);
            return;
        }
        temp = temp->next;
    }
    printf("Crop with ID %d not found.\n", id);
}

// Function to free memory before exiting
void deleteList(Node** head) {
    Node* current = *head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}