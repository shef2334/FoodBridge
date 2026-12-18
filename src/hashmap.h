#ifndef HASHMAP_H
#define HASHMAP_H

#define HASH_TABLE_SIZE 101
#define MAX_LOCATION_NAME 100

typedef struct LocationNode {
    char location[MAX_LOCATION_NAME];
    char* restaurants[50];
    char* ngos[50];
    int restaurant_count;
    int ngo_count;
    struct LocationNode* next;
} LocationNode;

typedef struct {
    LocationNode* table[HASH_TABLE_SIZE];
} LocationHashMap;

// Function declarations
unsigned int hash(const char* str);
void initLocationHashMap(LocationHashMap* map);
void addRestaurantToLocation(LocationHashMap* map, const char* location, const char* restaurant);
void addNGOToLocation(LocationHashMap* map, const char* location, const char* ngo);
void findMatchingNGOs(LocationHashMap* map, const char* restaurant_location);
void freeLocationHashMap(LocationHashMap* map);

#endif // HASHMAP_H