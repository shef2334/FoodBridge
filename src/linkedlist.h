#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct FoodInventoryNode {
    int food_id;
    char restaurant_name[100];
    char food_type[100];
    int available_quantity;
    int original_quantity;
    char status[20];
    struct FoodInventoryNode* next;
} FoodInventoryNode;

typedef struct {
    FoodInventoryNode* head;
    int total_items;
} FoodInventoryList;

// Function declarations
void initInventoryList(FoodInventoryList* list);
void addFoodToInventory(FoodInventoryList* list, int food_id, const char* restaurant, 
                       const char* food_type, int quantity);
int updateFoodQuantity(FoodInventoryList* list, int food_id, int allocated_quantity);
FoodInventoryNode* searchFood(FoodInventoryList* list, const char* restaurant, const char* food_type);
void displayInventory(FoodInventoryList* list);
void freeInventoryList(FoodInventoryList* list);

// File I/O functions
int saveInventoryToFile(FoodInventoryList* list, const char* filename);
int loadInventoryFromFile(FoodInventoryList* list, const char* filename);

#endif // LINKEDLIST_H
