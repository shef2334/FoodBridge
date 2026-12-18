#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <time.h>

#define MAX_FOOD_ITEMS 1000

typedef struct {
    char restaurant_name[100];
    char food_type[100];
    int quantity;
    time_t expiry_time;
    char location[100];
    int id;
} FoodItem;

typedef struct {
    FoodItem items[MAX_FOOD_ITEMS];
    int size;
} PriorityQueue;

// Function declarations
void initPriorityQueue(PriorityQueue* pq);
void swap(FoodItem* a, FoodItem* b);
void minHeapify(PriorityQueue* pq, int index);
void enqueueFoodItem(PriorityQueue* pq, FoodItem item);
FoodItem dequeueFoodItem(PriorityQueue* pq);
int isPriorityQueueEmpty(PriorityQueue* pq);
FoodItem peekFoodItem(PriorityQueue* pq);

// File I/O functions
int saveFoodItemsToFile(PriorityQueue* pq, const char* filename);
int loadFoodItemsFromFile(PriorityQueue* pq, const char* filename);

#endif // PRIORITY_QUEUE_H
