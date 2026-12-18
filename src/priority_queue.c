// priority_queue.c - Min Priority Queue for Food Items based on Expiry Time
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "priority_queue.h"

// Initialize Priority Queue
void initPriorityQueue(PriorityQueue* pq) {
    pq->size = 0;
    printf("Priority queue initialized\n");
}

// Helper function to swap two food items
void swap(FoodItem* a, FoodItem* b) {
    FoodItem temp = *a;
    *a = *b;
    *b = temp;
}

// Min-heapify to maintain priority queue property
void minHeapify(PriorityQueue* pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < pq->size && pq->items[left].expiry_time < pq->items[smallest].expiry_time)
        smallest = left;

    if (right < pq->size && pq->items[right].expiry_time < pq->items[smallest].expiry_time)
        smallest = right;

    if (smallest != index) {
        swap(&pq->items[index], &pq->items[smallest]);
        minHeapify(pq, smallest);
    }
}

// Insert food item into priority queue (based on expiry time)
void enqueueFoodItem(PriorityQueue* pq, FoodItem item) {
    if (pq->size >= MAX_FOOD_ITEMS) {
        printf("Priority Queue is full!\n");
        return;
    }

    int i = pq->size;
    pq->items[i] = item;
    pq->size++;

    // Heapify up
    while (i > 0 && pq->items[(i-1)/2].expiry_time > pq->items[i].expiry_time) {
        swap(&pq->items[i], &pq->items[(i-1)/2]);
        i = (i-1)/2;
    }

    printf("Food item added: %s from %s (Expires in %lld seconds)\n", 
       item.food_type, item.restaurant_name, (long long)(item.expiry_time - time(NULL)));
}

// Extract the food item with earliest expiry (highest priority)
FoodItem dequeueFoodItem(PriorityQueue* pq) {
    FoodItem nullItem = {0};

    if (pq->size <= 0) {
        printf("Priority Queue is empty!\n");
        return nullItem;
    }

    if (pq->size == 1) {
        pq->size--;
        return pq->items[0];
    }

    FoodItem root = pq->items[0];
    pq->items[0] = pq->items[pq->size - 1];
    pq->size--;
    minHeapify(pq, 0);

    printf("Dequeued food item: %s (Most urgent expiry)\n", root.food_type);
    return root;
}

// Check if priority queue is empty
int isPriorityQueueEmpty(PriorityQueue* pq) {
    return pq->size == 0;
}

// Get the top food item without removing it
FoodItem peekFoodItem(PriorityQueue* pq) {
    FoodItem nullItem = {0};
    if (pq->size <= 0) {
        printf("Priority Queue is empty!\n");
        return nullItem;
    }
    return pq->items[0];
}

// Save food items to file
int saveFoodItemsToFile(PriorityQueue* pq, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Cannot open file '%s' for writing!\n", filename);
        return 0;
    }

    fprintf(file, "# Food Items Priority Queue File\n");
    fprintf(file, "# Format: restaurant_name|food_type|quantity|expiry_time|location|id\n\n");

    int saved_count = 0;
    for (int i = 0; i < pq->size; i++) {
        fprintf(file, "%s|%s|%d|%ld|%s|%d\n",
               pq->items[i].restaurant_name,
               pq->items[i].food_type,
               pq->items[i].quantity,
               (long)pq->items[i].expiry_time,
               pq->items[i].location,
               pq->items[i].id);
        saved_count++;
    }

    fclose(file);
    printf("Saved %d food items to '%s'\n", saved_count, filename);
    return 1;
}

// Load food items from file
int loadFoodItemsFromFile(PriorityQueue* pq, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("File '%s' not found. Starting with empty food queue.\n", filename);
        return 0;
    }

    char line[500];
    int loaded_count = 0;

    // Skip header lines
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        FoodItem item = {0};
        long expiry_time;

        if (sscanf(line, "%99[^|]|%99[^|]|%d|%ld|%99[^|]|%d",
                   item.restaurant_name, item.food_type, &item.quantity,
                   &expiry_time, item.location, &item.id) == 6) {
            item.expiry_time = (time_t)expiry_time;
            enqueueFoodItem(pq, item);
            loaded_count++;
        }
    }

    fclose(file);
    printf("Loaded %d food items from '%s'\n", loaded_count, filename);
    return loaded_count;
}
