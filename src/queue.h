#ifndef QUEUE_H
#define QUEUE_H

#define MAX_REQUESTS 500

typedef struct {
    char ngo_name[100];
    char food_type_requested[100];
    int quantity_needed;
    char location[100];
    int priority_level;
    int request_id;
} FoodRequest;

typedef struct {
    FoodRequest requests[MAX_REQUESTS];
    int front;
    int rear;
    int count;
} RequestQueue;

// Function declarations
void initRequestQueue(RequestQueue* queue);
int isFull(RequestQueue* queue);
int isRequestQueueEmpty(RequestQueue* queue);
void enqueueRequest(RequestQueue* queue, FoodRequest request);
FoodRequest dequeueRequest(RequestQueue* queue);
FoodRequest peekRequest(RequestQueue* queue);
void displayQueueStatus(RequestQueue* queue);

// File I/O functions
int saveNGORequestsToFile(RequestQueue* queue, const char* filename);
int loadNGORequestsFromFile(RequestQueue* queue, const char* filename);

#endif // QUEUE_H
