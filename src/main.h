#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "priority_queue.h"
#include "hashmap.h"
#include "queue.h"
#include "linkedlist.h"
#include "auth.h"
#include "notifications.h"

// Global constants
#define MAX_STRING_LENGTH 100
#define SUCCESS 1
#define FAILURE 0

// Function declarations
void displayMenu();
void processRestaurantSubmission();
void processNGORequest();
void runMatchingAlgorithm();
void displaySystemStatus();

// Utility functions
void clearScreen();
void pressEnterToContinue();
int getValidInteger(const char* prompt, int min, int max);
void getValidString(const char* prompt, char* buffer, int max_length);
int confirmYesNo(const char* prompt);
int loginFlowForRole(int required_role, UserDatabase* db,
    UserSession* restaurantSession, UserSession* ngoSession);

#endif // MAIN_H
