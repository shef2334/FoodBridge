// queue.c - Regular Queue for FIFO Food Request Processing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

// Initialize queue
void initRequestQueue(RequestQueue* queue) {
    queue->front = 0;
    queue->rear = -1;
    queue->count = 0;
    printf("Request queue initialized\n");
}

// Check if queue is full
int isFull(RequestQueue* queue) {
    return queue->count == MAX_REQUESTS;
}

// Check if queue is empty
int isRequestQueueEmpty(RequestQueue* queue) {
    return queue->count == 0;
}

// Enqueue food request (FIFO)
void enqueueRequest(RequestQueue* queue, FoodRequest request) {
    if (isFull(queue)) {
        printf("Request queue is full! Cannot add more requests.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % MAX_REQUESTS;
    queue->requests[queue->rear] = request;
    queue->count++;

    printf("Food request added to queue: NGO '%s' needs %d units of '%s'\n", 
           request.ngo_name, request.quantity_needed, request.food_type_requested);
}

// Dequeue food request (FIFO)
FoodRequest dequeueRequest(RequestQueue* queue) {
    FoodRequest nullRequest = {0};

    if (isRequestQueueEmpty(queue)) {
        printf("Request queue is empty!\n");
        return nullRequest;
    }

    FoodRequest request = queue->requests[queue->front];
    queue->front = (queue->front + 1) % MAX_REQUESTS;
    queue->count--;

    printf("Processing request from NGO '%s' for %d units of '%s'\n", 
           request.ngo_name, request.quantity_needed, request.food_type_requested);

    return request;
}

// Peek at front request without removing
FoodRequest peekRequest(RequestQueue* queue) {
    FoodRequest nullRequest = {0};

    if (isRequestQueueEmpty(queue)) {
        printf("Request queue is empty!\n");
        return nullRequest;
    }

    return queue->requests[queue->front];
}

// Display queue status
void displayQueueStatus(RequestQueue* queue) {
    printf("   Total requests in queue: %d\n", queue->count);
    printf("   Queue capacity: %d\n", MAX_REQUESTS);
    printf("   Available slots: %d\n", MAX_REQUESTS - queue->count);

    if (!isRequestQueueEmpty(queue)) {
        FoodRequest next = peekRequest(queue);
        printf("   Next request to process: NGO '%s'\n", next.ngo_name);
    } else {
        printf("   (Queue is empty)\n");
    }
}

// Save NGO requests to file
int saveNGORequestsToFile(RequestQueue* queue, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Cannot open file '%s' for writing!\n", filename);
        return 0;
    }

    fprintf(file, "# NGO Requests Queue File\n");
    fprintf(file, "# Format: ngo_name|food_type_requested|quantity_needed|location|priority_level|request_id\n\n");

    int saved_count = 0;
    int index = queue->front;
    
    for (int i = 0; i < queue->count; i++) {
        FoodRequest* req = &queue->requests[index];
        fprintf(file, "%s|%s|%d|%s|%d|%d\n",
               req->ngo_name,
               req->food_type_requested,
               req->quantity_needed,
               req->location,
               req->priority_level,
               req->request_id);
        saved_count++;
        index = (index + 1) % MAX_REQUESTS;
    }

    fclose(file);
    printf("Saved %d NGO requests to '%s'\n", saved_count, filename);
    return 1;
}

// Load NGO requests from file
int loadNGORequestsFromFile(RequestQueue* queue, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("File '%s' not found. Starting with empty request queue.\n", filename);
        return 0;
    }

    char line[500];
    int loaded_count = 0;

    // Skip header lines
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        FoodRequest request = {0};

        if (sscanf(line, "%99[^|]|%99[^|]|%d|%99[^|]|%d|%d",
                   request.ngo_name, request.food_type_requested, &request.quantity_needed,
                   request.location, &request.priority_level, &request.request_id) == 6) {
            enqueueRequest(queue, request);
            loaded_count++;
        }
    }

    fclose(file);
    printf("Loaded %d NGO requests from '%s'\n", loaded_count, filename);
    return loaded_count;
}
