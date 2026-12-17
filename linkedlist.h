#ifndef LINKEDLIST_H
#define LINKEDLIST_H

/* Node in the singly linked list representing a registered driver */
typedef struct DriverNode {
    int driverId;
    char name[50];
    int currentZone;
    int isAvailable; /* 1 = Available, 0 = Busy */
    int totalTrips;
    struct DriverNode* next;
} DriverNode;

/*
 * DriverList maintains drivers in a linked list and tracks 'currentTurn'
 * to rotate ride assignments fairly among available drivers.
 */
typedef struct {
    DriverNode* head;
    DriverNode* tail;
    DriverNode* currentTurn;
    int count;
} DriverList;

/* Initializes an empty driver linked list */
void initDriverList(DriverList* list);

/* Adds a new driver to the linked list */
int addDriver(DriverList* list, int driverId, const char* name, int currentZone, int isAvailable);

/*
 * Assigns the next available driver in round-robin rotation order,
 * skipping any driver who is currently unavailable.
 * Returns pointer to the assigned DriverNode, or NULL if none available.
 */
DriverNode* assignNextAvailableDriver(DriverList* list, int newZone, int* prevZoneOut);

/* Restores a driver's availability and previous zone during trip rollback */
int restoreDriverAvailability(DriverList* list, int driverId, int previousZone);

/* Displays only currently available drivers */
void displayAvailableDrivers(const DriverList* list);

/* Displays all drivers and highlights who is next in rotation */
void displayDriverRotation(const DriverList* list);

/* Frees all dynamically allocated nodes in the driver linked list */
void freeDriverList(DriverList* list);

#endif
