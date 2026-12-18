// hashmap.c - Hash Map for Fast Restaurant-NGO Location Matching
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"

// Hash function using djb2 algorithm
unsigned int hash(const char* str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % HASH_TABLE_SIZE;
}

// Initialize hash map
void initLocationHashMap(LocationHashMap* map) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        map->table[i] = NULL;
    }
    printf("Location hash map initialized\n");
}

// Add restaurant to location in hash map
void addRestaurantToLocation(LocationHashMap* map, const char* location, const char* restaurant) {
    unsigned int index = hash(location);
    LocationNode* current = map->table[index];

    while (current != NULL) {
        if (strcmp(current->location, location) == 0) {
            for (int i = 0; i < current->restaurant_count; i++) {
                if (strcmp(current->restaurants[i], restaurant) == 0) {
                    return;
                }
            }
            
            if (current->restaurant_count < 50) {
                current->restaurants[current->restaurant_count] = malloc(strlen(restaurant) + 1);
                strcpy(current->restaurants[current->restaurant_count], restaurant);
                current->restaurant_count++;
                printf("Added restaurant '%s' to location '%s'\n", restaurant, location);
            }
            return;
        }
        current = current->next;
    }

    LocationNode* newNode = (LocationNode*)malloc(sizeof(LocationNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory for LocationNode");
        return;
    }
    
    strcpy(newNode->location, location);
    newNode->restaurants[0] = malloc(strlen(restaurant) + 1);
    strcpy(newNode->restaurants[0], restaurant);
    newNode->restaurant_count = 1;
    newNode->ngo_count = 0;
    newNode->next = map->table[index];
    map->table[index] = newNode;

    printf("Created new location '%s' and added restaurant '%s'\n", location, restaurant);
}

// Add NGO to location in hash map
void addNGOToLocation(LocationHashMap* map, const char* location, const char* ngo) {
    unsigned int index = hash(location);
    LocationNode* current = map->table[index];

    while (current != NULL) {
        if (strcmp(current->location, location) == 0) {
            for (int i = 0; i < current->ngo_count; i++) {
                if (strcmp(current->ngos[i], ngo) == 0) {
                    return;
                }
            }
            
            if (current->ngo_count < 50) {
                current->ngos[current->ngo_count] = malloc(strlen(ngo) + 1);
                strcpy(current->ngos[current->ngo_count], ngo);
                current->ngo_count++;
                printf("Added NGO '%s' to location '%s'\n", ngo, location);
            }
            return;
        }
        current = current->next;
    }

    LocationNode* newNode = (LocationNode*)malloc(sizeof(LocationNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory for LocationNode");
        return;
    }

    strcpy(newNode->location, location);
    newNode->ngos[0] = malloc(strlen(ngo) + 1);
    strcpy(newNode->ngos[0], ngo);
    newNode->ngo_count = 1;
    newNode->restaurant_count = 0;
    newNode->next = map->table[index];
    map->table[index] = newNode;

    printf("Created new location '%s' and added NGO '%s'\n", location, ngo);
}

// Find matching NGOs for a given restaurant location
void findMatchingNGOs(LocationHashMap* map, const char* restaurant_location) {
    unsigned int index = hash(restaurant_location);
    LocationNode* current = map->table[index];

    while (current != NULL) {
        if (strcmp(current->location, restaurant_location) == 0) {
            printf("\nMatching NGOs in '%s':\n", restaurant_location);
            if (current->ngo_count == 0) {
                printf("  (No NGOs currently registered in this area)\n");
            }
            for (int i = 0; i < current->ngo_count; i++) {
                printf("  - %s\n", current->ngos[i]);
            }
            return;
        }
        current = current->next;
    }

    printf("\nNo registered NGOs found for location '%s'.\n", restaurant_location);
}

// Free all memory allocated for location hash map
void freeLocationHashMap(LocationHashMap* map) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        LocationNode* current = map->table[i];
        while (current != NULL) {
            LocationNode* next = current->next;
            
            for (int j = 0; j < current->restaurant_count; j++) {
                free(current->restaurants[j]);
            }
            
            for (int j = 0; j < current->ngo_count; j++) {
                free(current->ngos[j]);
            }
            
            free(current);
            current = next;
        }
        map->table[i] = NULL;
    }
    printf("Location hash map memory freed.\n");
}