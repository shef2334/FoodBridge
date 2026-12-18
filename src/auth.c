// auth.c - User Authentication System for FoodBridge Platform
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "auth.h"

// Simple hash function for passwords (djb2 algorithm)
void hashPassword(const char* password, char* hash_output) {
    unsigned long hash = 5381;
    int c;
    const char* str = password;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    }
    
    sprintf(hash_output, "%016lx%016lx", hash, hash * 31);
}

// Hash function for username (for hash table indexing)
unsigned int hashUsername(const char* username) {
    unsigned int hash = 5381;
    int c;
    while ((c = *username++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % HASH_TABLE_SIZE_AUTH;
}

// Initialize user database
void initUserDatabase(UserDatabase* db) {
    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        db->table[i] = NULL;
    }
    db->total_users = 0;
    db->next_user_id = 1001;
    printf("User database initialized\n");
}

// Register a new user
int registerUser(UserDatabase* db, const char* username, const char* password, 
                 const char* email, int user_type, const char* org_name, const char* location) {
    // Check if user already exists
    if (findUser(db, username) != NULL) {
        printf("Username '%s' already exists!\n", username);
        return AUTH_USER_EXISTS;
    }

    // Validate input
    if (strlen(username) == 0 || strlen(username) >= MAX_USERNAME_LENGTH) {
        printf("Invalid username length!\n");
        return AUTH_FAILURE;
    }

    if (strlen(password) == 0 || strlen(password) >= MAX_PASSWORD_LENGTH) {
        printf("Invalid password length!\n");
        return AUTH_FAILURE;
    }

    // Create new user
    User* newUser = (User*)malloc(sizeof(User));
    if (newUser == NULL) {
        printf("Memory allocation failed!\n");
        return AUTH_FAILURE;
    }

    // Set user properties
    newUser->user_id = db->next_user_id++;
    strcpy(newUser->username, username);
    hashPassword(password, newUser->password_hash);
    strcpy(newUser->email, email);
    newUser->user_type = user_type;
    strcpy(newUser->organization_name, org_name);
    strcpy(newUser->location, location);
    newUser->created_at = time(NULL);
    newUser->is_active = 1;

    // Insert into hash table
    unsigned int index = hashUsername(username);
    newUser->next = db->table[index];
    db->table[index] = newUser;
    db->total_users++;

    printf("User '%s' registered successfully with ID: %d\n", username, newUser->user_id);
    return AUTH_SUCCESS;
}

// Initialize user session
void initUserSession(UserSession* session) {
    session->current_user = NULL;
    session->is_authenticated = 0;
    session->login_time = 0;
}

// Authenticate user (login)
int authenticateUser(UserDatabase* db, UserSession* session, const char* username, const char* password) {
    User* user = findUser(db, username);
    
    if (user == NULL) {
        printf("User '%s' not found!\n", username);
        return AUTH_USER_NOT_FOUND;
    }

    if (user->is_active == 0) {
        printf("User account is deactivated!\n");
        return AUTH_FAILURE;
    }

    // Hash the provided password and compare
    char password_hash[65];
    hashPassword(password, password_hash);
    
    if (strcmp(user->password_hash, password_hash) == 0) {
        session->current_user = user;
        session->is_authenticated = 1;
        session->login_time = time(NULL);
        printf("Authentication successful for user '%s' (%s)\n", username, getUserTypeString(user->user_type));
        return AUTH_SUCCESS;
    } else {
        printf("Invalid password for user '%s'\n", username);
        return AUTH_INVALID_PASSWORD;
    }
}

// Logout user
int logoutUser(UserSession* session) {
    if (session->is_authenticated && session->current_user != NULL) {
        printf("User '%s' logged out\n", session->current_user->username);
    }
    session->current_user = NULL;
    session->is_authenticated = 0;
    session->login_time = 0;
    return AUTH_SUCCESS;
}

// Check if user is authenticated
int isUserAuthenticated(UserSession* session) {
    return session->is_authenticated && session->current_user != NULL;
}

// Check if current user is a restaurant
int isRestaurantUser(UserSession* session) {
    if (!isUserAuthenticated(session)) {
        return 0;
    }
    return session->current_user->user_type == USER_TYPE_RESTAURANT;
}

// Check if current user is an NGO
int isNGOUser(UserSession* session) {
    if (!isUserAuthenticated(session)) {
        return 0;
    }
    return session->current_user->user_type == USER_TYPE_NGO;
}

// Get current authenticated user
User* getCurrentUser(UserSession* session) {
    if (isUserAuthenticated(session)) {
        return session->current_user;
    }
    return NULL;
}

// Get user type as string
const char* getUserTypeString(int user_type) {
    switch (user_type) {
        case USER_TYPE_RESTAURANT:
            return "Restaurant";
        case USER_TYPE_NGO:
            return "NGO";
        case USER_TYPE_ADMIN:
            return "Admin";
        default:
            return "Unknown";
    }
}

// Find user by username
User* findUser(UserDatabase* db, const char* username) {
    unsigned int index = hashUsername(username);
    User* current = db->table[index];
    while (current != NULL) {
        if (strcmp(current->username, username) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Find user by organization name
User* findUserByOrganization(UserDatabase* db, const char* org_name) {
    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        User* current = db->table[i];
        while (current != NULL) {
            if (strcmp(current->organization_name, org_name) == 0) {
                return current;
            }
            current = current->next;
        }
    }
    return NULL;
}

// Update user password
int updateUserPassword(UserDatabase* db, const char* username, const char* old_password, const char* new_password) {
    User* user = findUser(db, username);

    if (user == NULL) {
        printf("User '%s' not found!\n", username);
        return AUTH_USER_NOT_FOUND;
    }

    char old_password_hash[65];
    hashPassword(old_password, old_password_hash);
    
    if (strcmp(user->password_hash, old_password_hash) == 0) {
        if (strlen(new_password) == 0 || strlen(new_password) >= MAX_PASSWORD_LENGTH) {
            printf("Invalid new password length!\n");
            return AUTH_FAILURE;
        }

        hashPassword(new_password, user->password_hash);
        printf("Password updated successfully for user '%s'\n", username);
        return AUTH_SUCCESS;
    } else {
        printf("Invalid old password for user '%s'\n", username);
        return AUTH_INVALID_PASSWORD;
    }
}

// Deactivate a user account
int deactivateUser(UserDatabase* db, const char* username) {
    User* user = findUser(db, username);
    
    if (user == NULL) {
        printf("User '%s' not found!\n", username);
        return AUTH_USER_NOT_FOUND;
    }

    if (user->is_active == 0) {
        printf("User '%s' is already deactivated.\n", username);
        return AUTH_FAILURE;
    }

    user->is_active = 0;
    printf("User '%s' account deactivated successfully.\n", username);
    return AUTH_SUCCESS;
}

// Display user information
void displayUserInfo(User* user) {
    if (user == NULL) {
        printf("Error: User is NULL.\n");
        return;
    }
    printf("  ID: %d\n", user->user_id);
    printf("  Username: %s\n", user->username);
    printf("  Type: %s\n", getUserTypeString(user->user_type));
    printf("  Organization: %s\n", user->organization_name);
    printf("  Location: %s\n", user->location);
    printf("  Status: %s\n", user->is_active ? "Active" : "Inactive");
    printf("  Registered: %s", ctime(&user->created_at));
}

// Display all users in the database
void displayAllUsers(UserDatabase* db) {
    printf("\n=== All Users in Database (%d total) ===\n", db->total_users);
    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        User* current = db->table[i];
        while (current != NULL) {
            displayUserInfo(current);
            printf("------------------------\n");
            current = current->next;
        }
    }
}

// Save all users to a file
int saveUsersToFile(UserDatabase* db, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for saving users");
        return 0;
    }

    int saved_count = 0;
    fprintf(file, "user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n");

    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        User* current = db->table[i];
        while (current != NULL) {
            fprintf(file, "%d|%s|%s|%s|%d|%s|%s|%ld|%d\n",
                    current->user_id, current->username, current->password_hash,
                    current->email, current->user_type, current->organization_name,
                    current->location, (long)current->created_at, current->is_active);
            saved_count++;
            current = current->next;
        }
    }

    fclose(file);
    printf("Saved %d users to '%s'\n", saved_count, filename);
    return saved_count;
}

// Save users of a specific type to a file
int saveUsersToFileByType(UserDatabase* db, const char* filename, int type) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for saving users by type");
        return 0;
    }

    int saved_count = 0;
    fprintf(file, "user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n");

    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        User* current = db->table[i];
        while (current != NULL) {
            if (current->user_type == type) {
                fprintf(file, "%d|%s|%s|%s|%d|%s|%s|%ld|%d\n",
                        current->user_id, current->username, current->password_hash,
                        current->email, current->user_type, current->organization_name,
                        current->location, (long)current->created_at, current->is_active);
                saved_count++;
            }
            current = current->next;
        }
    }

    fclose(file);
    printf("Saved %d users of type %s to '%s'\n", saved_count, getUserTypeString(type), filename);
    return saved_count;
}

// Load users from a file
int loadUsersFromFile(UserDatabase* db, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Warning: File '%s' not found or could not be opened.\n", filename);
        return 0;
    }

    char line[512];
    int loaded_count = 0;
    
    // Skip header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;

        int user_id, user_type, is_active;
        char username[MAX_USERNAME_LENGTH];
        char password_hash[65];
        char email[MAX_EMAIL_LENGTH];
        char organization_name[100];
        char location[100];
        long created_at;

        if (sscanf(line, "%d|%49[^|]|%64[^|]|%99[^|]|%d|%99[^|]|%99[^|]|%ld|%d",
                   &user_id, username, password_hash, email, &user_type, 
                   organization_name, location, &created_at, &is_active) == 9) {
            
            if (findUser(db, username) != NULL) {
                continue;
            }

            User* newUser = (User*)malloc(sizeof(User));
            if (newUser == NULL) {
                printf("Memory allocation failed while loading users!\n");
                continue;
            }

            newUser->user_id = user_id;
            strcpy(newUser->username, username);
            strcpy(newUser->password_hash, password_hash);
            strcpy(newUser->email, email);
            newUser->user_type = user_type;
            strcpy(newUser->organization_name, organization_name);
            strcpy(newUser->location, location);
            newUser->created_at = (time_t)created_at;
            newUser->is_active = is_active;

            unsigned int index = hashUsername(username);
            newUser->next = db->table[index];
            db->table[index] = newUser;
            db->total_users++;
            loaded_count++;

            if (user_id >= db->next_user_id) {
                db->next_user_id = user_id + 1;
            }
        }
    }

    fclose(file);
    printf("Loaded %d users from '%s'\n", loaded_count, filename);
    return loaded_count;
}

// Free all memory allocated for user database
void freeUserDatabase(UserDatabase* db) {
    for (int i = 0; i < HASH_TABLE_SIZE_AUTH; i++) {
        User* current = db->table[i];
        while (current != NULL) {
            User* next = current->next;
            free(current);
            current = next;
        }
        db->table[i] = NULL;
    }
    db->total_users = 0;
    printf("User database memory freed.\n");
}
