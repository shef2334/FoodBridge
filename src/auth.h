#ifndef AUTH_H
#define AUTH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_USERS 1000
#define HASH_TABLE_SIZE_AUTH 101

// User types
#define USER_TYPE_RESTAURANT 1
#define USER_TYPE_NGO 2
#define USER_TYPE_ADMIN 3

// Authentication status
#define AUTH_SUCCESS 1
#define AUTH_FAILURE 0
#define AUTH_USER_EXISTS 2
#define AUTH_USER_NOT_FOUND 3
#define AUTH_INVALID_PASSWORD 4

typedef struct User {
    int user_id;
    char username[MAX_USERNAME_LENGTH];
    char password_hash[65];  // SHA-256 hash (64 chars + null terminator)
    char email[MAX_EMAIL_LENGTH];
    int user_type;  // 1=Restaurant, 2=NGO, 3=Admin
    char organization_name[100];
    char location[100];
    time_t created_at;
    int is_active;
    struct User* next;
} User;

typedef struct {
    User* table[HASH_TABLE_SIZE_AUTH];
    int total_users;
    int next_user_id;
} UserDatabase;

typedef struct {
    User* current_user;
    int is_authenticated;
    time_t login_time;
} UserSession;

// Function declarations
void initUserDatabase(UserDatabase* db);
unsigned int hashUsername(const char* username);
int registerUser(UserDatabase* db, const char* username, const char* password, 
                 const char* email, int user_type, const char* org_name, const char* location);
int authenticateUser(UserDatabase* db, UserSession* session, const char* username, const char* password);
int logoutUser(UserSession* session);
User* findUser(UserDatabase* db, const char* username);
User* findUserByOrganization(UserDatabase* db, const char* org_name);
int updateUserPassword(UserDatabase* db, const char* username, const char* old_password, const char* new_password);
int deactivateUser(UserDatabase* db, const char* username);
void displayUserInfo(User* user);
void displayAllUsers(UserDatabase* db);
void freeUserDatabase(UserDatabase* db);
void hashPassword(const char* password, char* hash_output);

// Session management functions
void initUserSession(UserSession* session);
int isUserAuthenticated(UserSession* session);
int isRestaurantUser(UserSession* session);
int isNGOUser(UserSession* session);
User* getCurrentUser(UserSession* session);
const char* getUserTypeString(int user_type);

// File I/O functions
int saveUsersToFile(UserDatabase* db, const char* filename);
int saveUsersToFileByType(UserDatabase* db, const char* filename, int type);
int loadUsersFromFile(UserDatabase* db, const char* filename);

#endif // AUTH_H
