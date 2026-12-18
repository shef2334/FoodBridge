#ifndef NOTIFICATIONS_H
#define NOTIFICATIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOTIFICATION_MESSAGE 500
#define MAX_NOTIFICATIONS 10000
#define NOTIFICATION_QUEUE_SIZE 1000

// Notification types
#define NOTIFICATION_TYPE_MATCH 1
#define NOTIFICATION_TYPE_FOOD_ADDED 2
#define NOTIFICATION_TYPE_REQUEST_RECEIVED 3
#define NOTIFICATION_TYPE_ALLOCATION_COMPLETE 4
#define NOTIFICATION_TYPE_EXPIRY_WARNING 5
#define NOTIFICATION_TYPE_SYSTEM_UPDATE 6

// Notification priority levels
#define NOTIFICATION_PRIORITY_LOW 1
#define NOTIFICATION_PRIORITY_MEDIUM 2
#define NOTIFICATION_PRIORITY_HIGH 3
#define NOTIFICATION_PRIORITY_URGENT 4

// Notification status
#define NOTIFICATION_STATUS_UNREAD 0
#define NOTIFICATION_STATUS_READ 1
#define NOTIFICATION_STATUS_ARCHIVED 2

typedef struct Notification {
    int notification_id;
    int user_id;
    int notification_type;
    int priority;
    int status;
    char message[MAX_NOTIFICATION_MESSAGE];
    char related_entity[100];
    time_t created_at;
    time_t read_at;
    time_t archived_at;
} Notification;

typedef struct {
    Notification* notifications[MAX_NOTIFICATIONS];
    int count;
    int next_notification_id;
} NotificationDatabase;

typedef struct {
    Notification notifications[NOTIFICATION_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} NotificationQueue;

// Function declarations
void initNotificationDatabase(NotificationDatabase* db);
void initNotificationQueue(NotificationQueue* queue);
int createNotification(NotificationDatabase* db, int user_id, int type, int priority, 
                      const char* message, const char* related_entity);
int enqueueNotification(NotificationQueue* queue, Notification notification);
Notification dequeueNotification(NotificationQueue* queue);
int markNotificationAsRead(NotificationDatabase* db, int notification_id);
int markNotificationAsArchived(NotificationDatabase* db, int notification_id);
Notification* getNotificationsForUser(NotificationDatabase* db, int user_id, int* count);
Notification* getUnreadNotificationsForUser(NotificationDatabase* db, int user_id, int* count);
void displayNotification(Notification* notification);
void displayAllNotificationsForUser(NotificationDatabase* db, int user_id);
int getUnreadCount(NotificationDatabase* db, int user_id);
void broadcastNotification(NotificationDatabase* db, int type, int priority, 
                          const char* message, const char* related_entity, int* user_ids, int user_count);
void freeNotificationDatabase(NotificationDatabase* db);
const char* getNotificationTypeString(int type);
const char* getNotificationPriorityString(int priority);

#endif // NOTIFICATIONS_H
