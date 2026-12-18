// notifications.c - Real-Time Updates and Notification System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "notifications.h"

// Initialize notification database
void initNotificationDatabase(NotificationDatabase* db) {
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        db->notifications[i] = NULL;
    }
    db->count = 0;
    db->next_notification_id = 1;
    printf("Notification database initialized\n");
}

// Initialize notification queue
void initNotificationQueue(NotificationQueue* queue) {
    queue->front = 0;
    queue->rear = -1;
    queue->count = 0;
    printf("Notification queue initialized\n");
}

// Get notification type as string
const char* getNotificationTypeString(int type) {
    switch (type) {
        case NOTIFICATION_TYPE_MATCH:
            return "Match";
        case NOTIFICATION_TYPE_FOOD_ADDED:
            return "Food Added";
        case NOTIFICATION_TYPE_REQUEST_RECEIVED:
            return "Request Received";
        case NOTIFICATION_TYPE_ALLOCATION_COMPLETE:
            return "Allocation Complete";
        case NOTIFICATION_TYPE_EXPIRY_WARNING:
            return "Expiry Warning";
        case NOTIFICATION_TYPE_SYSTEM_UPDATE:
            return "System Update";
        default:
            return "Unknown";
    }
}

// Get notification priority as string
const char* getNotificationPriorityString(int priority) {
    switch (priority) {
        case NOTIFICATION_PRIORITY_LOW:
            return "Low";
        case NOTIFICATION_PRIORITY_MEDIUM:
            return "Medium";
        case NOTIFICATION_PRIORITY_HIGH:
            return "High";
        case NOTIFICATION_PRIORITY_URGENT:
            return "Urgent";
        default:
            return "Unknown";
    }
}

// Create a new notification
int createNotification(NotificationDatabase* db, int user_id, int type, int priority, 
                      const char* message, const char* related_entity) {
    if (db->count >= MAX_NOTIFICATIONS) {
        printf("Notification database is full!\n");
        return 0;
    }

    int index = -1;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] == NULL) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("No available slot for new notification!\n");
        return 0;
    }

    Notification* newNotification = (Notification*)malloc(sizeof(Notification));
    if (newNotification == NULL) {
        printf("Memory allocation failed for notification!\n");
        return 0;
    }

    newNotification->notification_id = db->next_notification_id++;
    newNotification->user_id = user_id;
    newNotification->notification_type = type;
    newNotification->priority = priority;
    newNotification->status = NOTIFICATION_STATUS_UNREAD;
    strncpy(newNotification->message, message, MAX_NOTIFICATION_MESSAGE - 1);
    newNotification->message[MAX_NOTIFICATION_MESSAGE - 1] = '\0';
    strncpy(newNotification->related_entity, related_entity, 99);
    newNotification->related_entity[99] = '\0';
    newNotification->created_at = time(NULL);
    newNotification->read_at = 0;
    newNotification->archived_at = 0;

    db->notifications[index] = newNotification;
    db->count++;

    printf("[Notification] Created: ID %d for User %d (%s)\n", 
           newNotification->notification_id, user_id, getNotificationTypeString(type));

    return 1;
}

// Enqueue notification
int enqueueNotification(NotificationQueue* queue, Notification notification) {
    if (queue->count >= NOTIFICATION_QUEUE_SIZE) {
        printf("Notification queue is full!\n");
        return 0;
    }
    
    queue->rear = (queue->rear + 1) % NOTIFICATION_QUEUE_SIZE;
    queue->notifications[queue->rear] = notification;
    queue->count++;
    
    return 1;
}

// Dequeue notification
Notification dequeueNotification(NotificationQueue* queue) {
    Notification nullNotification = {0};
    if (queue->count == 0) {
        printf("Notification queue is empty!\n");
        return nullNotification;
    }
    
    Notification notification = queue->notifications[queue->front];
    queue->front = (queue->front + 1) % NOTIFICATION_QUEUE_SIZE;
    queue->count--;
    
    return notification;
}

// Mark notification as read
int markNotificationAsRead(NotificationDatabase* db, int notification_id) {
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && db->notifications[i]->notification_id == notification_id) {
            db->notifications[i]->status = NOTIFICATION_STATUS_READ;
            db->notifications[i]->read_at = time(NULL);
            printf("Notification %d marked as read\n", notification_id);
            return 1;
        }
    }
    printf("Notification %d not found!\n", notification_id);
    return 0;
}

// Mark notification as archived
int markNotificationAsArchived(NotificationDatabase* db, int notification_id) {
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && db->notifications[i]->notification_id == notification_id) {
            db->notifications[i]->status = NOTIFICATION_STATUS_ARCHIVED;
            db->notifications[i]->archived_at = time(NULL);
            printf("Notification %d marked as archived\n", notification_id);
            return 1;
        }
    }
    printf("Notification %d not found!\n", notification_id);
    return 0;
}

// Get all notifications for a user
Notification* getNotificationsForUser(NotificationDatabase* db, int user_id, int* count) {
    int max_count = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && db->notifications[i]->user_id == user_id) {
            max_count++;
        }
    }

    Notification* user_notifications = (Notification*)malloc(max_count * sizeof(Notification));
    if (user_notifications == NULL) {
        *count = 0;
        return NULL;
    }

    int current_index = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && db->notifications[i]->user_id == user_id) {
            user_notifications[current_index++] = *(db->notifications[i]);
        }
    }

    *count = current_index;
    return user_notifications;
}

// Get unread notifications for a user
Notification* getUnreadNotificationsForUser(NotificationDatabase* db, int user_id, int* count) {
    int max_count = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && 
            db->notifications[i]->user_id == user_id &&
            db->notifications[i]->status == NOTIFICATION_STATUS_UNREAD) {
            max_count++;
        }
    }

    Notification* unread_notifications = (Notification*)malloc(max_count * sizeof(Notification));
    if (unread_notifications == NULL) {
        *count = 0;
        return NULL;
    }

    int current_index = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && 
            db->notifications[i]->user_id == user_id &&
            db->notifications[i]->status == NOTIFICATION_STATUS_UNREAD) {
            unread_notifications[current_index++] = *(db->notifications[i]);
        }
    }

    *count = current_index;
    return unread_notifications;
}

// Display a single notification
void displayNotification(Notification* notification) {
    if (notification == NULL) return;

    const char* status_str = (notification->status == NOTIFICATION_STATUS_UNREAD) ? "UNREAD" :
                             (notification->status == NOTIFICATION_STATUS_READ) ? "READ" : "ARCHIVED";
    
    printf("[%s] (%s, P:%s) ID %d: %s (Entity: %s)\n",
           status_str,
           getNotificationTypeString(notification->notification_type),
           getNotificationPriorityString(notification->priority),
           notification->notification_id,
           notification->message,
           notification->related_entity);
}

// Display all notifications for a user
void displayAllNotificationsForUser(NotificationDatabase* db, int user_id) {
    printf("\n=== Notifications for User ID %d ===\n", user_id);
    int count = 0;
    int unread_count = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && db->notifications[i]->user_id == user_id) {
            displayNotification(db->notifications[i]);
            if (db->notifications[i]->status == NOTIFICATION_STATUS_UNREAD) {
                unread_count++;
            }
            count++;
        }
    }

    if (count == 0) {
        printf("No notifications found for this user.\n");
    } else {
        printf("Total notifications: %d (Unread: %d)\n", count, unread_count);
    }
    printf("====================================\n");
}

// Get count of unread notifications for a user
int getUnreadCount(NotificationDatabase* db, int user_id) {
    int count = 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL && 
            db->notifications[i]->user_id == user_id &&
            db->notifications[i]->status == NOTIFICATION_STATUS_UNREAD) {
            count++;
        }
    }
    return count;
}

// Broadcast notification to multiple users
void broadcastNotification(NotificationDatabase* db, int type, int priority, 
                          const char* message, const char* related_entity, int* user_ids, int user_count) {
    printf("\nBroadcasting notification to %d users...\n", user_count);
    
    for (int i = 0; i < user_count; i++) {
        createNotification(db, user_ids[i], type, priority, message, related_entity);
    }
    
    printf("Broadcast complete\n");
}

// Free all memory allocated for notification database
void freeNotificationDatabase(NotificationDatabase* db) {
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        if (db->notifications[i] != NULL) {
            free(db->notifications[i]);
            db->notifications[i] = NULL;
        }
    }
    db->count = 0;
    printf("Notification database memory freed.\n");
}
