// // main.c - FoodBridge Platform Main Application
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>  // Added this line for strcmp
// #include <time.h>
// #ifdef _WIN32
// #include <windows.h>
// #endif
// #include "priority_queue.h"
// #include "hashmap.h"
// #include "queue.h"
// #include "linkedlist.h"
// #include "auth.h"
// #include "notifications.h"

// // Function prototypes
// void displayMenu();
// void processRestaurantSubmission();
// void processNGORequest();
// void runMatchingAlgorithm();
// void displaySystemStatus();

// // Global data structures
// PriorityQueue foodPriorityQueue;
// LocationHashMap locationMap;
// RequestQueue ngoRequestQueue;
// FoodInventoryList inventoryList;
// UserDatabase userDatabase;
// NotificationDatabase notificationDatabase;
// NotificationQueue notificationQueue;
// UserSession restaurantSession;
// UserSession ngoSession;

// int main() {
//     // Initialize all data structures
//     initPriorityQueue(&foodPriorityQueue);
//     initLocationHashMap(&locationMap);
//     initRequestQueue(&ngoRequestQueue);
//     initInventoryList(&inventoryList);
//     initUserDatabase(&userDatabase);
//     initNotificationDatabase(&notificationDatabase);
//     initNotificationQueue(&notificationQueue);
//     initUserSession(&restaurantSession);
//     initUserSession(&ngoSession);

//     printf("\n================================\n");
//     printf("   FOODBRIDGE PLATFORM STARTED   \n");
//     printf("================================\n");
//     printf("Connecting Restaurants with NGOs to reduce food waste\n\n");

//     // Load data from files
//     printf("=== LOADING DATA FROM FILES ===\n");
//     // Load restaurant users
//     loadUsersFromFile(&userDatabase, "data/restaurant_users.txt");
//     // Load NGO users
//     loadUsersFromFile(&userDatabase, "data/ngo_users.txt");
//     // Load legacy users.txt for backward compatibility
//     loadUsersFromFile(&userDatabase, "data/users.txt");
//     loadInventoryFromFile(&inventoryList, "data/inventory.txt");
//     loadFoodItemsFromFile(&foodPriorityQueue, "data/food_items.txt");
//     loadNGORequestsFromFile(&ngoRequestQueue, "data/ngo_requests.txt");
//     printf("\n");

//     // User Registration and Authentication
//     printf("=== USER REGISTRATION ===\n");
//     registerUser(&userDatabase, "green_bistro", "password123", "green@bistro.com", 
//                  USER_TYPE_RESTAURANT, "Green Bistro", "Mumbai");
//     registerUser(&userDatabase, "hope_foundation", "hope2024", "contact@hopefoundation.org", 
//                  USER_TYPE_NGO, "Hope Foundation", "Mumbai");
//     registerUser(&userDatabase, "spice_corner", "spice123", "info@spicecorner.com", 
//                  USER_TYPE_RESTAURANT, "Spice Corner", "Mumbai");
//     registerUser(&userDatabase, "care_trust", "care2024", "info@caretrust.org", 
//                  USER_TYPE_NGO, "Care Trust", "Mumbai");
    
//     printf("\n=== RESTAURANT AUTHENTICATION ===\n");
//     // Restaurant login
//     authenticateUser(&userDatabase, &restaurantSession, "green_bistro", "password123");
//     if (isRestaurantUser(&restaurantSession)) {
//         User* restaurantUser = getCurrentUser(&restaurantSession);
//         printf("Restaurant '%s' is now authenticated and can submit food\n", 
//                restaurantUser->organization_name);
//         displayUserInfo(restaurantUser);
//     }
    
//     printf("\n=== NGO AUTHENTICATION ===\n");
//     // NGO login
//     authenticateUser(&userDatabase, &ngoSession, "hope_foundation", "hope2024");
//     if (isNGOUser(&ngoSession)) {
//         User* ngoUser = getCurrentUser(&ngoSession);
//         printf("NGO '%s' is now authenticated and can request food\n", 
//                ngoUser->organization_name);
//         displayUserInfo(ngoUser);
//     }
    
//     printf("\n");

//     // Sample data setup
//     printf("Setting up sample data...\n");

//     // Authenticated Restaurant Operations
//     printf("=== AUTHENTICATED RESTAURANT OPERATIONS ===\n");
//     if (isRestaurantUser(&restaurantSession)) {
//         User* restaurantUser = getCurrentUser(&restaurantSession);
        
//         // Add restaurant to location map
//         addRestaurantToLocation(&locationMap, restaurantUser->location, restaurantUser->organization_name);
        
//         // Restaurant submits food (only authenticated restaurants can do this)
//         printf("Restaurant '%s' submitting food items...\n", restaurantUser->organization_name);
//         addFoodToInventory(&inventoryList, 1, restaurantUser->organization_name, "Rice & Dal", 50);
        
//         FoodItem food1 = {0};
//         strcpy(food1.restaurant_name, restaurantUser->organization_name);
//         strcpy(food1.food_type, "Rice & Dal");
//         food1.quantity = 50;
//         food1.expiry_time = time(NULL) + 7200;  // 2 hours
//         strcpy(food1.location, restaurantUser->location);
//         food1.id = 1;
        
//         enqueueFoodItem(&foodPriorityQueue, food1);
        
//         // Notify restaurant
//         createNotification(&notificationDatabase, restaurantUser->user_id, NOTIFICATION_TYPE_FOOD_ADDED, 
//                           NOTIFICATION_PRIORITY_MEDIUM, 
//                           "Your food item 'Rice & Dal' has been added to the system", "Rice & Dal");
//     } else {
//         printf("ERROR: Restaurant not authenticated! Cannot submit food.\n");
//     }
    
//     // Authenticated NGO Operations
//     printf("\n=== AUTHENTICATED NGO OPERATIONS ===\n");
//     if (isNGOUser(&ngoSession)) {
//         User* ngoUser = getCurrentUser(&ngoSession);
        
//         // Add NGO to location map
//         addNGOToLocation(&locationMap, ngoUser->location, ngoUser->organization_name);
        
//         // NGO submits food request (only authenticated NGOs can do this)
//         printf("NGO '%s' submitting food request...\n", ngoUser->organization_name);
//         FoodRequest request1 = {0};
//         strcpy(request1.ngo_name, ngoUser->organization_name);
//         strcpy(request1.food_type_requested, "Any Food");
//         request1.quantity_needed = 40;
//         strcpy(request1.location, ngoUser->location);
//         request1.priority_level = 2;
//         request1.request_id = 1001;
        
//         enqueueRequest(&ngoRequestQueue, request1);
        
//         // Notify NGO
//         createNotification(&notificationDatabase, ngoUser->user_id, NOTIFICATION_TYPE_REQUEST_RECEIVED, 
//                           NOTIFICATION_PRIORITY_HIGH, 
//                           "Your food request for 40 units has been received", "Any Food");
//     } else {
//         printf("ERROR: NGO not authenticated! Cannot request food.\n");
//     }
    
//     // Add additional sample data for demonstration
//     printf("\n=== ADDITIONAL SAMPLE DATA ===\n");
//     addRestaurantToLocation(&locationMap, "Mumbai", "Spice Corner");
//     addNGOToLocation(&locationMap, "Mumbai", "Care Trust");
    
//     // Add more food items (from other restaurants)
//     addFoodToInventory(&inventoryList, 2, "Spice Corner", "Vegetable Curry", 30);
//     FoodItem food2 = {"Spice Corner", "Vegetable Curry", 30, time(NULL) + 3600, "Mumbai", 2};
//     enqueueFoodItem(&foodPriorityQueue, food2);
    
//     // Add more NGO requests
//     FoodRequest request2 = {"Care Trust", "Vegetarian", 20, "Mumbai", 2, 1002};
//     enqueueRequest(&ngoRequestQueue, request2);

//     printf("\nSample data setup complete!\n");

//     // Display system status
//     displaySystemStatus();

//     // Simulate matching algorithm
//     printf("\n=== Running Food Matching Algorithm ===\n");
//     runMatchingAlgorithm();

//     // Display updated system status
//     printf("\n=== Final System Status ===\n");
//     displaySystemStatus();

//     // Display notifications for authenticated users
//     printf("\n=== NOTIFICATIONS FOR AUTHENTICATED USERS ===\n");
//     if (isRestaurantUser(&restaurantSession)) {
//         User* restaurantUser = getCurrentUser(&restaurantSession);
//         printf("\nNotifications for Restaurant: %s\n", restaurantUser->organization_name);
//         displayAllNotificationsForUser(&notificationDatabase, restaurantUser->user_id);
//         printf("Unread count: %d\n", getUnreadCount(&notificationDatabase, restaurantUser->user_id));
//     }
    
//     if (isNGOUser(&ngoSession)) {
//         User* ngoUser = getCurrentUser(&ngoSession);
//         printf("\nNotifications for NGO: %s\n", ngoUser->organization_name);
//         displayAllNotificationsForUser(&notificationDatabase, ngoUser->user_id);
//         printf("Unread count: %d\n", getUnreadCount(&notificationDatabase, ngoUser->user_id));
//     }

//     // Save all data to files before cleanup
//     printf("\n=== SAVING DATA TO FILES ===\n");
    
//     // Create data directory if it doesn't exist (platform-specific)
//     #ifdef _WIN32
//     system("if not exist data mkdir data");
//     #else
//     system("mkdir -p data");
//     #endif
    
//     // Save users to separate files based on user type
//     saveUsersToFileByType(&userDatabase, "data/restaurant_users.txt", USER_TYPE_RESTAURANT);
//     saveUsersToFileByType(&userDatabase, "data/ngo_users.txt", USER_TYPE_NGO);
//     saveInventoryToFile(&inventoryList, "data/inventory.txt");
//     saveFoodItemsToFile(&foodPriorityQueue, "data/food_items.txt");
//     saveNGORequestsToFile(&ngoRequestQueue, "data/ngo_requests.txt");
//     printf("\n");

//     // Cleanup
//     freeInventoryList(&inventoryList);
//     freeUserDatabase(&userDatabase);
//     freeNotificationDatabase(&notificationDatabase);

//     printf("\nFoodBridge platform session ended.\n");
//     return 0;
// }

// void runMatchingAlgorithm() {
//     printf("\nStarting automatic food matching process...\n");

//     // Process highest priority food items first
//     while (!isPriorityQueueEmpty(&foodPriorityQueue) && !isRequestQueueEmpty(&ngoRequestQueue)) {
//         // Get the most urgent food item (shortest expiry)
//         FoodItem urgentFood = dequeueFoodItem(&foodPriorityQueue);

//         // Get the next NGO request
//         FoodRequest ngoRequest = dequeueRequest(&ngoRequestQueue);

//         printf("\n--- Matching Process ---\n");
//         printf("Processing food: %s from %s (%d units)\n", 
//                urgentFood.food_type, urgentFood.restaurant_name, urgentFood.quantity);
//         printf("NGO request: %s needs %d units at %s\n", 
//                ngoRequest.ngo_name, ngoRequest.quantity_needed, ngoRequest.location);

//         // Check location compatibility
//         if (strcmp(urgentFood.location, ngoRequest.location) == 0) {
//             // Same location - proceed with allocation
//             if (urgentFood.quantity >= ngoRequest.quantity_needed) {
//                 // Full allocation possible
//                 int remaining = urgentFood.quantity - ngoRequest.quantity_needed;

//                 printf("✓ MATCH SUCCESSFUL!\n");
//                 printf("  Allocated: %d units to %s\n", ngoRequest.quantity_needed, ngoRequest.ngo_name);
//                 printf("  Remaining: %d units\n", remaining);

//                 // Update inventory
//                 updateFoodQuantity(&inventoryList, urgentFood.id, ngoRequest.quantity_needed);

//                 // Real-time notification: Notify restaurant and NGO about successful match
//                 // Find users by organization name (since food items use organization names)
//                 User* restaurantUser = findUserByOrganization(&userDatabase, urgentFood.restaurant_name);
//                 User* ngoUser = findUserByOrganization(&userDatabase, ngoRequest.ngo_name);
                
//                 if (restaurantUser != NULL) {
//                     char match_msg[500];
//                     sprintf(match_msg, "Your food '%s' (%d units) has been matched with %s", 
//                            urgentFood.food_type, ngoRequest.quantity_needed, ngoRequest.ngo_name);
//                     createNotification(&notificationDatabase, restaurantUser->user_id, 
//                                       NOTIFICATION_TYPE_MATCH, NOTIFICATION_PRIORITY_HIGH, 
//                                       match_msg, urgentFood.food_type);
//                 }
                
//                 if (ngoUser != NULL) {
//                     char match_msg[500];
//                     sprintf(match_msg, "Food match found! %s from %s (%d units) allocated to you", 
//                            urgentFood.food_type, urgentFood.restaurant_name, ngoRequest.quantity_needed);
//                     createNotification(&notificationDatabase, ngoUser->user_id, 
//                                       NOTIFICATION_TYPE_ALLOCATION_COMPLETE, NOTIFICATION_PRIORITY_URGENT, 
//                                       match_msg, urgentFood.restaurant_name);
//                 }

//                 // If there are remaining units, put them back in priority queue
//                 if (remaining > 0) {
//                     urgentFood.quantity = remaining;
//                     enqueueFoodItem(&foodPriorityQueue, urgentFood);
//                     printf("  Remaining food added back to priority queue\n");
//                 }

//             } else {
//                 // Partial allocation
//                 printf("✓ PARTIAL MATCH!\n");
//                 printf("  Available: %d units, Needed: %d units\n", 
//                        urgentFood.quantity, ngoRequest.quantity_needed);
//                 printf("  Allocated all %d available units to %s\n", 
//                        urgentFood.quantity, ngoRequest.ngo_name);

//                 // Update inventory  
//                 updateFoodQuantity(&inventoryList, urgentFood.id, urgentFood.quantity);

//                 // Real-time notification: Notify about partial match
//                 User* restaurantUser = findUserByOrganization(&userDatabase, urgentFood.restaurant_name);
//                 User* ngoUser = findUserByOrganization(&userDatabase, ngoRequest.ngo_name);
                
//                 if (restaurantUser != NULL) {
//                     char partial_msg[500];
//                     sprintf(partial_msg, "Partial match: %d units of '%s' allocated to %s (requested %d)", 
//                            urgentFood.quantity, urgentFood.food_type, ngoRequest.ngo_name, 
//                            ngoRequest.quantity_needed);
//                     createNotification(&notificationDatabase, restaurantUser->user_id, 
//                                       NOTIFICATION_TYPE_MATCH, NOTIFICATION_PRIORITY_MEDIUM, 
//                                       partial_msg, urgentFood.food_type);
//                 }
                
//                 if (ngoUser != NULL) {
//                     char partial_msg[500];
//                     sprintf(partial_msg, "Partial allocation: Received %d units of '%s' from %s (requested %d)", 
//                            urgentFood.quantity, urgentFood.food_type, urgentFood.restaurant_name,
//                            ngoRequest.quantity_needed);
//                     createNotification(&notificationDatabase, ngoUser->user_id, 
//                                       NOTIFICATION_TYPE_ALLOCATION_COMPLETE, NOTIFICATION_PRIORITY_HIGH, 
//                                       partial_msg, urgentFood.restaurant_name);
//                 }

//                 // Create new request for remaining needs
//                 ngoRequest.quantity_needed -= urgentFood.quantity;
//                 enqueueRequest(&ngoRequestQueue, ngoRequest);
//                 printf("  Updated request for remaining %d units added back to queue\n", 
//                        ngoRequest.quantity_needed);
//             }
//         } else {
//             printf("✗ Location mismatch: Food in %s, NGO in %s\n", 
//                    urgentFood.location, ngoRequest.location);
//             printf("  Putting both back in respective queues for next iteration\n");

//             // Put both back in queues for potential future matches
//             enqueueFoodItem(&foodPriorityQueue, urgentFood);
//             enqueueRequest(&ngoRequestQueue, ngoRequest);
//             break;  // Exit this round of matching
//         }
//     }

//     printf("\nMatching algorithm completed this round.\n");
// }

// void displaySystemStatus() {
//     printf("\n=== FOODBRIDGE SYSTEM STATUS ===\n");

//     // Priority Queue Status
//     printf("\n1. PRIORITY QUEUE STATUS:\n");
//     printf("   Food items awaiting allocation: %d\n", foodPriorityQueue.size);
//     if (!isPriorityQueueEmpty(&foodPriorityQueue)) {
//         FoodItem next = peekFoodItem(&foodPriorityQueue);
//         printf("   Most urgent item: %s from %s\n", next.food_type, next.restaurant_name);
//         time_t current_time = time(NULL);
//         printf("   Time until expiry: %lld seconds\n", (long long)(next.expiry_time - current_time));

//     }

//     // Request Queue Status  
//     printf("\n2. NGO REQUEST QUEUE STATUS:\n");
//     displayQueueStatus(&ngoRequestQueue);

//     // Inventory Status
//     printf("\n3. FOOD INVENTORY:\n");
//     displayInventory(&inventoryList);

//     // Location Mapping Demo
//     printf("\n4. LOCATION-BASED MATCHING:\n");
//     findMatchingNGOs(&locationMap, "Mumbai");
//     findMatchingNGOs(&locationMap, "Delhi");

//     printf("\n================================\n");
// }



// main.c - FoodBridge Platform Main Application
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "priority_queue.h"
#include "hashmap.h"
#include "queue.h"
#include "linkedlist.h"
#include "auth.h"
#include "notifications.h"
#include "main.h"

// Function prototypes
void displayMenu();
void processRestaurantSubmission();
void processNGORequest();
void runMatchingAlgorithm();
void displaySystemStatus();

// Global data structures
PriorityQueue foodPriorityQueue;
LocationHashMap locationMap;
RequestQueue ngoRequestQueue;
FoodInventoryList inventoryList;
UserDatabase userDatabase;
NotificationDatabase notificationDatabase;
NotificationQueue notificationQueue;
UserSession restaurantSession;
UserSession ngoSession;

int main() {
    int choice = 0;
    char username_input[MAX_USERNAME_LENGTH];
    char password_input[MAX_PASSWORD_LENGTH];
    char email_input[MAX_EMAIL_LENGTH];
    char org_name_input[100];
    char location_input[100];
    int user_type_input;

    // Initialize all data structures
    initPriorityQueue(&foodPriorityQueue);
    initLocationHashMap(&locationMap);
    initRequestQueue(&ngoRequestQueue);
    initInventoryList(&inventoryList);
    initUserDatabase(&userDatabase);
    initNotificationDatabase(&notificationDatabase);
    initNotificationQueue(&notificationQueue);
    initUserSession(&restaurantSession);
    initUserSession(&ngoSession);

    printf("\n================================\n");
    printf("   FOODBRIDGE PLATFORM STARTED   \n");
    printf("================================\n");
    printf("Connecting Restaurants with NGOs to reduce food waste\n\n");

    // Load data from files
    printf("=== LOADING DATA FROM FILES ===\n");
    // Create data directory if it doesn't exist
    #ifdef _WIN32
    system("if not exist data mkdir data");
    #else
    system("mkdir -p data");
    #endif
    
    loadUsersFromFile(&userDatabase, "data/restaurant_users.txt");
    loadUsersFromFile(&userDatabase, "data/ngo_users.txt");
    loadUsersFromFile(&userDatabase, "data/users.txt");
    loadInventoryFromFile(&inventoryList, "data/inventory.txt");
    loadFoodItemsFromFile(&foodPriorityQueue, "data/food_items.txt");
    loadNGORequestsFromFile(&ngoRequestQueue, "data/ngo_requests.txt");
    printf("\n");

    // Register default users if database is empty
    if (userDatabase.total_users == 0) {
        printf("=== CREATING DEFAULT USERS ===\n");
        registerUser(&userDatabase, "green_bistro", "password123", "green@bistro.com", 
                     USER_TYPE_RESTAURANT, "Green Bistro", "Mumbai");
        registerUser(&userDatabase, "hope_foundation", "hope2024", "contact@hopefoundation.org", 
                     USER_TYPE_NGO, "Hope Foundation", "Mumbai");
        registerUser(&userDatabase, "spice_corner", "spice123", "info@spicecorner.com", 
                     USER_TYPE_RESTAURANT, "Spice Corner", "Mumbai");
        registerUser(&userDatabase, "care_trust", "care2024", "info@caretrust.org", 
                     USER_TYPE_NGO, "Care Trust", "Mumbai");
        printf("\n");
    }

    // Main application loop
    while (1) {
        displayMenu();
        choice = getValidInteger("Enter your choice: ", 1, 9);
        
        switch (choice) {
            case 1: // Login/Register
                clearScreen();
                printf("--- Login / Register ---\n");

                if (isUserAuthenticated(&restaurantSession) || isUserAuthenticated(&ngoSession)) {
                    printf("You are already logged in. Please log out first before logging in as another user.\n");
                    pressEnterToContinue();
                    break;
                }
                
                
                // Check for existing session first (Home page rule)
                if (isUserAuthenticated(&restaurantSession) || isUserAuthenticated(&ngoSession)) {
                    printf("╔════════════════════════════════════════════════════════════╗\n");
                    printf("║              ALREADY LOGGED IN                             ║\n");
                    printf("╠════════════════════════════════════════════════════════════╣\n");
                    printf("║  You are already logged in.                                ║\n");
                    printf("║  Please log out first before logging in as another user.  ║\n");
                    printf("╚════════════════════════════════════════════════════════════╝\n");
                    pressEnterToContinue();
                    break;
                }
                
                printf("Select action:\n");
                printf("  1. Register\n");
                printf("  2. Login\n");
                int auth_choice = getValidInteger("Enter choice: ", 1, 2);

                if (auth_choice == 1) {
                    // REGISTRATION
                    printf("\n--- Register ---\n");
                    getValidString("Username: ", username_input, MAX_USERNAME_LENGTH);
                    getValidString("Password: ", password_input, MAX_PASSWORD_LENGTH);
                    getValidString("Email: ", email_input, MAX_EMAIL_LENGTH);
                    getValidString("Organization Name: ", org_name_input, 100);
                    getValidString("Location: ", location_input, 100);
                    user_type_input = getValidInteger("User Type (1: Restaurant, 2: NGO): ", 1, 2);
                    
                    registerUser(&userDatabase, username_input, password_input, email_input, 
                                 user_type_input, org_name_input, location_input);
                } else {
                    // LOGIN
                    printf("\n--- Login ---\n");
                    getValidString("Username: ", username_input, MAX_USERNAME_LENGTH);
                    getValidString("Password: ", password_input, MAX_PASSWORD_LENGTH);
                    user_type_input = getValidInteger("User Type (1: Restaurant, 2: NGO): ", 1, 2);

                    // Prevent login if already logged in as different type
                    if (user_type_input == USER_TYPE_RESTAURANT && isUserAuthenticated(&ngoSession)) {
                        printf("╔════════════════════════════════════════════════════════════╗\n");
                        printf("║                    LOGIN BLOCKED                           ║\n");
                        printf("╠════════════════════════════════════════════════════════════╣\n");
                        printf("║  You are currently logged in as an NGO.                    ║\n");
                        printf("║  Please log out first before logging in as Restaurant.    ║\n");
                        printf("╚════════════════════════════════════════════════════════════╝\n");
                        pressEnterToContinue();
                        break;
                    }
                    
                    if (user_type_input == USER_TYPE_NGO && isUserAuthenticated(&restaurantSession)) {
                        printf("╔════════════════════════════════════════════════════════════╗\n");
                        printf("║                    LOGIN BLOCKED                           ║\n");
                        printf("╠════════════════════════════════════════════════════════════╣\n");
                        printf("║  You are currently logged in as a Restaurant.              ║\n");
                        printf("║  Please log out first before logging in as NGO.           ║\n");
                        printf("╚════════════════════════════════════════════════════════════╝\n");
                        pressEnterToContinue();
                        break;
                    }

                    // Attempt authentication
                    if (user_type_input == USER_TYPE_RESTAURANT) {
                        int result = authenticateUser(&userDatabase, &restaurantSession, username_input, password_input);
                        if (result == AUTH_SUCCESS) {
                            // Explicitly clear NGO session on successful restaurant login
                            logoutUser(&ngoSession);
                            printf("✓ Restaurant login successful!\n");
                        }
                    } else if (user_type_input == USER_TYPE_NGO) {
                        int result = authenticateUser(&userDatabase, &ngoSession, username_input, password_input);
                        if (result == AUTH_SUCCESS) {
                            // Explicitly clear restaurant session on successful NGO login
                            logoutUser(&restaurantSession);
                            printf("✓ NGO login successful!\n");
                        }
                    }
                }
                pressEnterToContinue();
                break;
            
            case 2: // Logout
                clearScreen();
                printf("--- Logout ---\n");
                
                int logged_out = 0;
                
                if (isUserAuthenticated(&restaurantSession)) {
                    User* user = getCurrentUser(&restaurantSession);
                    printf("Logging out Restaurant user: %s\n", user->username);
                    logoutUser(&restaurantSession);
                    logged_out = 1;
                    
                    // Safety: Clear NGO session too
                    logoutUser(&ngoSession);
                }
                
                if (isUserAuthenticated(&ngoSession)) {
                    User* user = getCurrentUser(&ngoSession);
                    printf("Logging out NGO user: %s\n", user->username);
                    logoutUser(&ngoSession);
                    logged_out = 1;
                    
                    // Safety: Clear Restaurant session too
                    logoutUser(&restaurantSession);
                }
                
                if (!logged_out) {
                    printf("You are not currently logged in.\n");
                } else {
                    printf("✓ Logout successful. All sessions cleared.\n");
                }
                
                pressEnterToContinue();
                break;
            
            case 3: // Restaurant Dashboard
                clearScreen();
                printf("--- Restaurant Dashboard ---\n");

                // If logged in as NGO, require logout then login as Restaurant
// If logged in as NGO, require logout then login as Restaurant
if (isUserAuthenticated(&ngoSession)) {
    if (confirmYesNo("You are logged in as an NGO. Log out and log in as Restaurant now?")) {
        logoutUser(&ngoSession);
        if (loginFlowForRole(USER_TYPE_RESTAURANT, &userDatabase, &restaurantSession, &ngoSession) == AUTH_SUCCESS) {
            processRestaurantSubmission();
        } else {
            printf("Access denied: login as Restaurant required.\n");
        }
    } else {
        printf("Access denied: please log out first, then log in as Restaurant.\n");
    }
    pressEnterToContinue();
    break;
}

// If not logged in, require login as Restaurant
if (!isUserAuthenticated(&restaurantSession)) {
    if (confirmYesNo("Not logged in. Log in as Restaurant to enter this dashboard?")) {
        if (loginFlowForRole(USER_TYPE_RESTAURANT, &userDatabase, &restaurantSession, &ngoSession) == AUTH_SUCCESS) {
            processRestaurantSubmission();
        } else {
            printf("Access denied: login as Restaurant required.\n");
        }
    } else {
        printf("Access denied: login required to access Restaurant Dashboard.\n");
    }
    pressEnterToContinue();
    break;
}

// Already logged in as Restaurant → proceed
processRestaurantSubmission();
pressEnterToContinue();
break;

                
                // Check if NGO is logged in - block access
                if (isUserAuthenticated(&ngoSession)) {
                    printf("╔════════════════════════════════════════════════════════════╗\n");
                    printf("║            ACCESS DENIED - WRONG USER TYPE                 ║\n");
                    printf("╠════════════════════════════════════════════════════════════╣\n");
                    printf("║  You are currently logged in as an NGO.                    ║\n");
                    printf("║  Please log out first to access the Restaurant Dashboard.  ║\n");
                    printf("╚════════════════════════════════════════════════════════════╝\n");
                    pressEnterToContinue();
                    break;
                }
                
                // Check if restaurant is logged in - allow access
                if (isRestaurantUser(&restaurantSession)) {
                    processRestaurantSubmission();
                } else {
                    printf("╔════════════════════════════════════════════════════════════╗\n");
                    printf("║                 ACCESS DENIED - NOT LOGGED IN              ║\n");
                    printf("╠════════════════════════════════════════════════════════════╣\n");
                    printf("║  Please log in as a Restaurant to access this dashboard.   ║\n");
                    printf("╚════════════════════════════════════════════════════════════╝\n");
                }
                pressEnterToContinue();
                break;
            
            case 4: // NGO Dashboard
                clearScreen();
                printf("--- NGO Dashboard ---\n");
                
                // If logged in as Restaurant, require logout then login as NGO
if (isUserAuthenticated(&restaurantSession)) {
    if (confirmYesNo("You are logged in as a Restaurant. Log out and log in as NGO now?")) {
        logoutUser(&restaurantSession);
        if (loginFlowForRole(USER_TYPE_NGO, &userDatabase, &restaurantSession, &ngoSession) == AUTH_SUCCESS) {
            processNGORequest();
        } else {
            printf("Access denied: login as NGO required.\n");
        }
    } else {
        printf("Access denied: please log out first, then log in as NGO.\n");
    }
    pressEnterToContinue();
    break;
}

// If not logged in, require login as NGO
if (!isUserAuthenticated(&ngoSession)) {
    if (confirmYesNo("Not logged in. Log in as NGO to enter this dashboard?")) {
        if (loginFlowForRole(USER_TYPE_NGO, &userDatabase, &restaurantSession, &ngoSession) == AUTH_SUCCESS) {
            processNGORequest();
        } else {
            printf("Access denied: login as NGO required.\n");
        }
    } else {
        printf("Access denied: login required to access NGO Dashboard.\n");
    }
    pressEnterToContinue();
    break;
}

// Already logged in as NGO → proceed
processNGORequest();
pressEnterToContinue();
break;


                // Check if Restaurant is logged in - block access
                if (isUserAuthenticated(&restaurantSession)) {
                    printf("╔════════════════════════════════════════════════════════════╗\n");
                    printf("║            ACCESS DENIED - WRONG USER TYPE                 ║\n");
                    printf("╠════════════════════════════════════════════════════════════╣\n");
                    printf("║  You are currently logged in as a Restaurant.              ║\n");
                    printf("║  Please log out first to access the NGO Dashboard.         ║\n");
                    printf("╚════════════════════════════════════════════════════════════╝\n");
                    pressEnterToContinue();
                    break;
                }
                
                // Check if NGO is logged in - allow access
                if (isNGOUser(&ngoSession)) {
                    processNGORequest();
                } else {
                    printf("╔════════════════════════════════════════════════════════════╗\n");
                    printf("║                 ACCESS DENIED - NOT LOGGED IN              ║\n");
                    printf("╠════════════════════════════════════════════════════════════╣\n");
                    printf("║  Please log in as an NGO to access this dashboard.         ║\n");
                    printf("╚════════════════════════════════════════════════════════════╝\n");
                }
                pressEnterToContinue();
                break;

            case 5: // Run Matching Algorithm
                clearScreen();
                runMatchingAlgorithm();
                pressEnterToContinue();
                break;

            case 6: // Display Notifications
                clearScreen();
                printf("--- Notifications ---\n");
                User* activeUser = NULL;
                if (isUserAuthenticated(&restaurantSession)) {
                    activeUser = getCurrentUser(&restaurantSession);
                } else if (isUserAuthenticated(&ngoSession)) {
                    activeUser = getCurrentUser(&ngoSession);
                }

                if (activeUser) {
                    displayAllNotificationsForUser(&notificationDatabase, activeUser->user_id);
                } else {
                    printf("Please log in to view your notifications.\n");
                }
                pressEnterToContinue();
                break;

            case 7: // Display System Status
                clearScreen();
                displaySystemStatus();
                pressEnterToContinue();
                break;

            case 8: // Save Data
                clearScreen();
                printf("--- Save Data ---\n");
                saveUsersToFile(&userDatabase, "data/users_backup.txt");
                saveUsersToFileByType(&userDatabase, "data/restaurant_users.txt", USER_TYPE_RESTAURANT);
                saveUsersToFileByType(&userDatabase, "data/ngo_users.txt", USER_TYPE_NGO);
                saveInventoryToFile(&inventoryList, "data/inventory.txt");
                saveFoodItemsToFile(&foodPriorityQueue, "data/food_items.txt");
                saveNGORequestsToFile(&ngoRequestQueue, "data/ngo_requests.txt");
                printf("✓ All data saved successfully.\n");
                pressEnterToContinue();
                break;

            case 9: // Exit
                printf("\n=== SAVING DATA BEFORE EXIT ===\n");
                saveUsersToFileByType(&userDatabase, "data/restaurant_users.txt", USER_TYPE_RESTAURANT);
                saveUsersToFileByType(&userDatabase, "data/ngo_users.txt", USER_TYPE_NGO);
                saveInventoryToFile(&inventoryList, "data/inventory.txt");
                saveFoodItemsToFile(&foodPriorityQueue, "data/food_items.txt");
                saveNGORequestsToFile(&ngoRequestQueue, "data/ngo_requests.txt");
                
                printf("\n=== CLEANUP ===\n");
                freeLocationHashMap(&locationMap);
                freeInventoryList(&inventoryList);
                freeUserDatabase(&userDatabase);
                freeNotificationDatabase(&notificationDatabase);
                
                printf("\n✓ Exiting FoodBridge Platform. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
                pressEnterToContinue();
        }
    }

    return 0;
}

// Function definitions

void displayMenu() {
    // Determine if a user is logged in
    int isAuthenticated = isUserAuthenticated(&restaurantSession) || isUserAuthenticated(&ngoSession);
    User* user = isUserAuthenticated(&restaurantSession) ? getCurrentUser(&restaurantSession) : getCurrentUser(&ngoSession);

    clearScreen();
    printf("════════════════════════════════════════\n");
    printf("        FOODBRIDGE MENU         \n");
    printf("════════════════════════════════════════\n");

    if (isAuthenticated) {
        printf("Logged in as: %s (%s)\n", user->username, getUserTypeString(user->user_type));
        int unread_count = getUnreadCount(&notificationDatabase, user->user_id);
        printf("Unread Notifications: %d\n", unread_count);
        printf("────────────────────────────────────────\n");
    } else {
        printf("Status: Not Logged In\n");
        printf("────────────────────────────────────────\n");
    }

    printf("1. Login / Register\n");
    printf("2. Logout\n");
    printf("3. Restaurant Dashboard (Submit Food)\n");
    printf("4. NGO Dashboard (Request Food)\n");
    printf("5. Run Matching Algorithm\n");
    printf("6. Display Notifications\n");
    printf("7. Display System Status\n");
    printf("8. Save Data\n");
    printf("9. Exit\n");
    printf("════════════════════════════════════════\n");
}

void processRestaurantSubmission() {
    User* restaurantUser = getCurrentUser(&restaurantSession);
    if (!restaurantUser) {
        printf("Error: Not logged in as a Restaurant.\n");
        return;
    }
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║              RESTAURANT FOOD SUBMISSION                    ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\nWelcome, %s (%s)!\n", restaurantUser->organization_name, restaurantUser->location);

    char food_type[100];
    int quantity;
    int expiry_hours;
    
    // Auto-increment food ID
    static int food_id_counter = 1000;
    food_id_counter++;

    getValidString("Enter Food Type (e.g., Rice, Bread, Curry): ", food_type, 100);
    quantity = getValidInteger("Enter Quantity (units): ", 1, 10000);
    expiry_hours = getValidInteger("Enter Hours Until Expiry: ", 1, 72);

    // 1. Add to Inventory List
    addFoodToInventory(&inventoryList, food_id_counter, restaurantUser->organization_name, food_type, quantity);

    // 2. Add to Priority Queue (for matching)
    FoodItem newFood = {0};
    strcpy(newFood.restaurant_name, restaurantUser->organization_name);
    strcpy(newFood.food_type, food_type);
    newFood.quantity = quantity;
    newFood.expiry_time = time(NULL) + (expiry_hours * 3600);
    strcpy(newFood.location, restaurantUser->location);
    newFood.id = food_id_counter;
    enqueueFoodItem(&foodPriorityQueue, newFood);

    // 3. Add restaurant to location map (if not already present)
    addRestaurantToLocation(&locationMap, restaurantUser->location, restaurantUser->organization_name);

    // 4. Notify Restaurant
    char msg[200];
    sprintf(msg, "Successfully submitted %d units of %s (expires in %d hours)", 
            quantity, food_type, expiry_hours);
    createNotification(&notificationDatabase, restaurantUser->user_id, 
                      NOTIFICATION_TYPE_FOOD_ADDED, NOTIFICATION_PRIORITY_MEDIUM, msg, food_type);
    
    printf("\n✓ Food submission successful!\n");
    printf("  Food ID: %d\n", food_id_counter);
    printf("  Food Type: %s\n", food_type);
    printf("  Quantity: %d units\n", quantity);
    printf("  Expiry: %d hours from now\n", expiry_hours);
    
    // 5. Show potential NGO matches in this location
    printf("\n--- Potential NGO Matches in Your Location ---\n");
    findMatchingNGOs(&locationMap, restaurantUser->location);
}

void processNGORequest() {
    User* ngoUser = getCurrentUser(&ngoSession);
    if (!ngoUser) {
        printf("Error: Not logged in as an NGO.\n");
        return;
    }

    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                   NGO FOOD REQUEST                         ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\nWelcome, %s (%s)!\n", ngoUser->organization_name, ngoUser->location);

    char food_type[100];
    int quantity;
    int priority;
    
    // Auto-increment request ID
    static int request_id_counter = 2000;
    request_id_counter++;

    getValidString("Enter Food Type Requested (e.g., Any Food, Rice, Bread): ", food_type, 100);
    quantity = getValidInteger("Enter Quantity Needed (units): ", 1, 10000);
    priority = getValidInteger("Enter Priority Level (1: Low, 2: Medium, 3: High, 4: Urgent): ", 1, 4);

    // 1. Enqueue Request
    FoodRequest newRequest = {0};
    strcpy(newRequest.ngo_name, ngoUser->organization_name);
    strcpy(newRequest.food_type_requested, food_type);
    newRequest.quantity_needed = quantity;
    strcpy(newRequest.location, ngoUser->location);
    newRequest.priority_level = priority;
    newRequest.request_id = request_id_counter;
    enqueueRequest(&ngoRequestQueue, newRequest);

    // 2. Add NGO to location map (if not already present)
    addNGOToLocation(&locationMap, ngoUser->location, ngoUser->organization_name);

    // 3. Notify NGO
    char msg[200];
    sprintf(msg, "Request for %d units of %s submitted (Priority: %s)", 
            quantity, food_type, getNotificationPriorityString(priority));
    createNotification(&notificationDatabase, ngoUser->user_id, 
                      NOTIFICATION_TYPE_REQUEST_RECEIVED, priority, msg, food_type);

    printf("\n✓ Food request submitted successfully!\n");
    printf("  Request ID: %d\n", request_id_counter);
    printf("  Food Type: %s\n", food_type);
    printf("  Quantity: %d units\n", quantity);
    printf("  Priority: %s\n", getNotificationPriorityString(priority));
    
    // 4. Check for immediate matches in inventory
    printf("\n--- Checking for Available Food in Your Location ---\n");
    int found_match = 0;
    FoodInventoryNode* current = inventoryList.head;
    while (current != NULL) {
        // Check if food is in same location and available
        User* foodRestaurant = findUserByOrganization(&userDatabase, current->restaurant_name);
        if (foodRestaurant != NULL && 
            strcmp(foodRestaurant->location, ngoUser->location) == 0 &&
            current->available_quantity > 0) {
            printf("  ✓ %s from %s: %d units available\n", 
                   current->food_type, current->restaurant_name, current->available_quantity);
            found_match = 1;
        }
        current = current->next;
    }
    
    if (!found_match) {
        printf("  No immediate matches found. Your request has been queued.\n");
    }
}

void runMatchingAlgorithm() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║           RUNNING FOOD MATCHING ALGORITHM                  ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");

    if (isPriorityQueueEmpty(&foodPriorityQueue)) {
        printf("\n✗ No food items available in the priority queue.\n");
        return;
    }
    
    if (isRequestQueueEmpty(&ngoRequestQueue)) {
        printf("\n✗ No NGO requests in the queue.\n");
        return;
    }

    int matches_found = 0;
    int max_iterations = 10; // Limit iterations to prevent infinite loop
    int iteration = 0;

    while (!isPriorityQueueEmpty(&foodPriorityQueue) && 
           !isRequestQueueEmpty(&ngoRequestQueue) && 
           iteration < max_iterations) {
        
        iteration++;
        
        // Get most urgent food item
        FoodItem urgentFood = dequeueFoodItem(&foodPriorityQueue);
        
        // Get next NGO request
        FoodRequest ngoRequest = dequeueRequest(&ngoRequestQueue);

        printf("\n--- Match Attempt %d ---\n", iteration);
        printf("Food: %s from %s (%d units) at %s\n", 
               urgentFood.food_type, urgentFood.restaurant_name, urgentFood.quantity, urgentFood.location);
        printf("Request: %s needs %d units at %s\n", 
               ngoRequest.ngo_name, ngoRequest.quantity_needed, ngoRequest.location);

        // Check location compatibility
        if (strcmp(urgentFood.location, ngoRequest.location) == 0) {
            matches_found++;
            
            if (urgentFood.quantity >= ngoRequest.quantity_needed) {
                // Full allocation
                printf("✓ FULL MATCH SUCCESSFUL!\n");
                printf("  Allocated: %d units to %s\n", ngoRequest.quantity_needed, ngoRequest.ngo_name);
                
                int remaining = urgentFood.quantity - ngoRequest.quantity_needed;
                updateFoodQuantity(&inventoryList, urgentFood.id, ngoRequest.quantity_needed);

                // Notify both parties
                User* restaurantUser = findUserByOrganization(&userDatabase, urgentFood.restaurant_name);
                User* ngoUser = findUserByOrganization(&userDatabase, ngoRequest.ngo_name);
                
                if (restaurantUser != NULL) {
                    char match_msg[500];
                    sprintf(match_msg, "MATCH: %d units of '%s' allocated to %s", 
                           ngoRequest.quantity_needed, urgentFood.food_type, ngoRequest.ngo_name);
                    createNotification(&notificationDatabase, restaurantUser->user_id, 
                                      NOTIFICATION_TYPE_MATCH, NOTIFICATION_PRIORITY_HIGH, 
                                      match_msg, ngoRequest.ngo_name);
                }
                
                if (ngoUser != NULL) {
                    char match_msg[500];
                    sprintf(match_msg, "SUCCESS: Received %d units of '%s' from %s", 
                           ngoRequest.quantity_needed, urgentFood.food_type, urgentFood.restaurant_name);
                    createNotification(&notificationDatabase, ngoUser->user_id, 
                                      NOTIFICATION_TYPE_ALLOCATION_COMPLETE, NOTIFICATION_PRIORITY_URGENT, 
                                      match_msg, urgentFood.restaurant_name);
                }

                // Re-queue remaining food if any
                if (remaining > 0) {
                    urgentFood.quantity = remaining;
                    enqueueFoodItem(&foodPriorityQueue, urgentFood);
                    printf("  Remaining %d units re-queued\n", remaining);
                }
            } else {
                // Partial allocation
                printf("✓ PARTIAL MATCH!\n");
                printf("  Allocated: %d units (out of %d requested)\n", 
                       urgentFood.quantity, ngoRequest.quantity_needed);
                
                updateFoodQuantity(&inventoryList, urgentFood.id, urgentFood.quantity);

                // Notify both parties
                User* restaurantUser = findUserByOrganization(&userDatabase, urgentFood.restaurant_name);
                User* ngoUser = findUserByOrganization(&userDatabase, ngoRequest.ngo_name);
                
                if (restaurantUser != NULL) {
                    char partial_msg[500];
                    sprintf(partial_msg, "PARTIAL MATCH: All %d units of '%s' allocated to %s", 
                           urgentFood.quantity, urgentFood.food_type, ngoRequest.ngo_name);
                    createNotification(&notificationDatabase, restaurantUser->user_id, 
                                      NOTIFICATION_TYPE_MATCH, NOTIFICATION_PRIORITY_MEDIUM, 
                                      partial_msg, ngoRequest.ngo_name);
                }
                
                if (ngoUser != NULL) {
                    char partial_msg[500];
                    sprintf(partial_msg, "PARTIAL: Received %d units of '%s' from %s (requested %d)", 
                           urgentFood.quantity, urgentFood.food_type, urgentFood.restaurant_name,
                           ngoRequest.quantity_needed);
                    createNotification(&notificationDatabase, ngoUser->user_id, 
                                      NOTIFICATION_TYPE_ALLOCATION_COMPLETE, NOTIFICATION_PRIORITY_HIGH, 
                                      partial_msg, urgentFood.restaurant_name);
                }

                // Update request for remaining quantity
                ngoRequest.quantity_needed -= urgentFood.quantity;
                enqueueRequest(&ngoRequestQueue, ngoRequest);
                printf("  Request updated for remaining %d units\n", ngoRequest.quantity_needed);
            }
        } else {
            printf("✗ Location mismatch\n");
            printf("  Re-queuing both for future matching\n");
            
            // Put both back
            enqueueFoodItem(&foodPriorityQueue, urgentFood);
            enqueueRequest(&ngoRequestQueue, ngoRequest);
            break; // Exit this round
        }
    }

    printf("\n════════════════════════════════════════\n");
    printf("Matching round completed.\n");
    printf("Total matches found: %d\n", matches_found);
    printf("════════════════════════════════════════\n");
}

// Helpers for dashboard access
int confirmYesNo(const char* prompt);
int loginFlowForRole(int required_role, UserDatabase* db,UserSession* restaurantSession, UserSession* ngoSession);

void displaySystemStatus() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║              FOODBRIDGE SYSTEM STATUS                      ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");

    // 1. Priority Queue Status
    printf("\n1. PRIORITY QUEUE (Food Items):\n");
    printf("   Total items: %d\n", foodPriorityQueue.size);
    if (!isPriorityQueueEmpty(&foodPriorityQueue)) {
        FoodItem next = peekFoodItem(&foodPriorityQueue);
        printf("   Most urgent: %s from %s\n", next.food_type, next.restaurant_name);
        time_t current_time = time(NULL);
        long long seconds_left = (long long)(next.expiry_time - current_time);
        printf("   Time until expiry: %lld seconds (%.1f hours)\n", 
               seconds_left, seconds_left / 3600.0);
    } else {
        printf("   (Queue is empty)\n");
    }

    // 2. Request Queue Status  
    printf("\n2. NGO REQUEST QUEUE:\n");
    displayQueueStatus(&ngoRequestQueue);

    // 3. Inventory Status
    printf("\n3. FOOD INVENTORY:\n");
    displayInventory(&inventoryList);

    // 4. User Statistics
    printf("\n4. USER STATISTICS:\n");
    printf("   Total registered users: %d\n", userDatabase.total_users);
    
    // 5. Session Status
    printf("\n5. ACTIVE SESSIONS:\n");
    if (isUserAuthenticated(&restaurantSession)) {
        User* user = getCurrentUser(&restaurantSession);
        printf("   Restaurant: %s (%s)\n", user->username, user->organization_name);
    } else {
        printf("   Restaurant: (None)\n");
    }
    
    if (isUserAuthenticated(&ngoSession)) {
        User* user = getCurrentUser(&ngoSession);
        printf("   NGO: %s (%s)\n", user->username, user->organization_name);
    } else {
        printf("   NGO: (None)\n");
    }

    printf("\n════════════════════════════════════════════════════════════\n");
}

// Utility functions

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        printf("\033[H\033[J");
    #endif
}

void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
    getchar();
}

int getValidInteger(const char* prompt, int min, int max) {
    int value;
    char buffer[100];
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &value) == 1 && value >= min && value <= max) {
                return value;
            }
        }
        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
    }
}

void getValidString(const char* prompt, char* buffer, int max_length) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, max_length, stdin)) {
            buffer[strcspn(buffer, "\n")] = 0;
            if (strlen(buffer) > 0) {
                return;
            }
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

int confirmYesNo(const char* prompt) {
    char ans[8];
    printf("%s [y/N]: ", prompt);
    if (!fgets(ans, sizeof(ans), stdin)) return 0;
    return ans[0] == 'y' || ans[0] == 'Y';
}

int loginFlowForRole(int required_role, UserDatabase* db,
                     UserSession* restaurantSession, UserSession* ngoSession) {
    char username_input[MAX_USERNAME_LENGTH];
    char password_input[MAX_PASSWORD_LENGTH];

    printf("\n--- Login (%s) ---\n", getUserTypeString(required_role));
    printf("Username: ");
    if (!fgets(username_input, sizeof(username_input), stdin)) return AUTH_FAILURE;
    username_input[strcspn(username_input, "\n")] = 0;

    printf("Password: ");
    if (!fgets(password_input, sizeof(password_input), stdin)) return AUTH_FAILURE;
    password_input[strcspn(password_input, "\n")] = 0;

    if (required_role == USER_TYPE_RESTAURANT) {
        logoutUser(ngoSession);  // enforce single role session
        return authenticateUser(db, restaurantSession, username_input, password_input);
    } else if (required_role == USER_TYPE_NGO) {
        logoutUser(restaurantSession);  // enforce single role session
        return authenticateUser(db, ngoSession, username_input, password_input);
    }
    return AUTH_FAILURE;
}