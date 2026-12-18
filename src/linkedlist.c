// linkedlist.c - Linked List for Dynamic Food Inventory Management
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linkedlist.h"

// Initialize inventory list
void initInventoryList(FoodInventoryList* list) {
    list->head = NULL;
    list->total_items = 0;
    printf("Inventory list initialized\n");
}

// Add new food item to inventory
void addFoodToInventory(FoodInventoryList* list, int food_id, const char* restaurant, 
                       const char* food_type, int quantity) {
    FoodInventoryNode* newNode = (FoodInventoryNode*)malloc(sizeof(FoodInventoryNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory for FoodInventoryNode");
        return;
    }

    newNode->food_id = food_id;
    strcpy(newNode->restaurant_name, restaurant);
    strcpy(newNode->food_type, food_type);
    newNode->available_quantity = quantity;
    newNode->original_quantity = quantity;
    strcpy(newNode->status, "available");
    newNode->next = list->head;

    list->head = newNode;
    list->total_items++;

    printf("Added to inventory: %s from %s (%d units available)\n", 
           food_type, restaurant, quantity);
}

// Update food quantity after allocation
int updateFoodQuantity(FoodInventoryList* list, int food_id, int allocated_quantity) {
    FoodInventoryNode* current = list->head;

    while (current != NULL) {
        if (current->food_id == food_id) {
            if (current->available_quantity >= allocated_quantity) {
                current->available_quantity -= allocated_quantity;

                if (current->available_quantity == 0) {
                    strcpy(current->status, "allocated");
                }

                printf("Updated inventory: Food ID %d, Remaining quantity: %d\n", 
                       food_id, current->available_quantity);
                return 1;
            } else {
                printf("Insufficient quantity for Food ID %d. Available: %d, Requested: %d\n", 
                       food_id, current->available_quantity, allocated_quantity);
                return 0;
            }
        }
        current = current->next;
    }

    printf("Food ID %d not found in inventory\n", food_id);
    return 0;
}

// Search for a food item by restaurant and food type
FoodInventoryNode* searchFood(FoodInventoryList* list, const char* restaurant, const char* food_type) {
    FoodInventoryNode* current = list->head;

    while (current != NULL) {
        if (strcmp(current->restaurant_name, restaurant) == 0 &&
            strcmp(current->food_type, food_type) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Display all items in the inventory
void displayInventory(FoodInventoryList* list) {
    FoodInventoryNode* current = list->head;
    printf("  Total Inventory Items: %d\n", list->total_items);
    printf("  ID | Restaurant | Food Type | Available Qty | Original Qty | Status\n");
    printf("  ---|------------|-----------|---------------|--------------|--------\n");

    if (current == NULL) {
        printf("  (Inventory is empty)\n");
        return;
    }

    while (current != NULL) {
        printf("  %d | %s | %s | %d | %d | %s\n",
               current->food_id, current->restaurant_name, current->food_type,
               current->available_quantity, current->original_quantity, current->status);
        current = current->next;
    }
}

// Save inventory to a file
int saveInventoryToFile(FoodInventoryList* list, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for saving inventory");
        return 0;
    }

    int saved_count = 0;
    fprintf(file, "food_id|restaurant_name|food_type|available_quantity|original_quantity|status\n");

    FoodInventoryNode* current = list->head;
    while (current != NULL) {
        fprintf(file, "%d|%s|%s|%d|%d|%s\n",
                current->food_id, current->restaurant_name, current->food_type,
                current->available_quantity, current->original_quantity, current->status);
        saved_count++;
        current = current->next;
    }

    fclose(file);
    printf("Saved %d inventory items to '%s'\n", saved_count, filename);
    return saved_count;
}

// Load inventory from a file
int loadInventoryFromFile(FoodInventoryList* list, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Warning: File '%s' not found.\n", filename);
        return 0;
    }

    char line[512];
    int loaded_count = 0;

    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;

        int food_id;
        char restaurant_name[100];
        char food_type[100];
        int available_quantity;
        int original_quantity;
        char status[20];

        if (sscanf(line, "%d|%99[^|]|%99[^|]|%d|%d|%19[^\n]",
                   &food_id, restaurant_name, food_type, &available_quantity,
                   &original_quantity, status) == 6) {
            
            FoodInventoryNode* newNode = (FoodInventoryNode*)malloc(sizeof(FoodInventoryNode));
            if (newNode == NULL) {
                continue;
            }

            newNode->food_id = food_id;
            strcpy(newNode->restaurant_name, restaurant_name);
            strcpy(newNode->food_type, food_type);
            newNode->available_quantity = available_quantity;
            newNode->original_quantity = original_quantity;
            strcpy(newNode->status, status);
            newNode->next = list->head;
            list->head = newNode;
            list->total_items++;
            loaded_count++;
        }
    }

    fclose(file);
    printf("Loaded %d inventory items from '%s'\n", loaded_count, filename);
    return loaded_count;
}

// Free memory allocated for inventory list
void freeInventoryList(FoodInventoryList* list) {
    FoodInventoryNode* current = list->head;
    FoodInventoryNode* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->total_items = 0;
    printf("Food inventory list memory freed.\n");
}
