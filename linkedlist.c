#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linkedlist.h"

void initDriverList(DriverList* list) {
    list->head = NULL;
    list->tail = NULL;
    list->currentTurn = NULL;
    list->count = 0;
}

int addDriver(DriverList* list, int driverId, const char* name, int currentZone, int isAvailable) {
    /* Prevent duplicate driver IDs */
    DriverNode* temp = list->head;
    while (temp != NULL) {
        if (temp->driverId == driverId) {
            return 0;
        }
        temp = temp->next;
    }

    DriverNode* newNode = (DriverNode*)malloc(sizeof(DriverNode));
    if (newNode == NULL) {
        return 0;
    }

    newNode->driverId = driverId;
    strncpy(newNode->name, name, sizeof(newNode->name) - 1);
    newNode->name[sizeof(newNode->name) - 1] = '\0';
    newNode->currentZone = currentZone;
    newNode->isAvailable = isAvailable ? 1 : 0;
    newNode->totalTrips = 0;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
        list->currentTurn = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }

    list->count++;
    return 1;
}

DriverNode* assignNextAvailableDriver(DriverList* list, int newZone, int* prevZoneOut) {
    if (list->head == NULL || list->count == 0) {
        return NULL;
    }

    if (list->currentTurn == NULL) {
        list->currentTurn = list->head;
    }

    DriverNode* probe = list->currentTurn;
    /* Check at most 'count' nodes so we make one full rotation at most */
    for (int checked = 0; checked < list->count; checked++) {
        if (probe->isAvailable == 1) {
            if (prevZoneOut != NULL) {
                *prevZoneOut = probe->currentZone;
            }
            probe->isAvailable = 0;
            probe->currentZone = newZone;
            probe->totalTrips++;

            /* Move rotation pointer to the next driver (wrap to head at end) */
            list->currentTurn = (probe->next != NULL) ? probe->next : list->head;
            return probe;
        }

        /* Skip unavailable driver and move to next node in list */
        probe = (probe->next != NULL) ? probe->next : list->head;
    }

    return NULL; /* All drivers are currently busy */
}

int restoreDriverAvailability(DriverList* list, int driverId, int previousZone) {
    DriverNode* temp = list->head;
    while (temp != NULL) {
        if (temp->driverId == driverId) {
            temp->isAvailable = 1;
            temp->currentZone = previousZone;
            if (temp->totalTrips > 0) {
                temp->totalTrips--;
            }
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void displayAvailableDrivers(const DriverList* list) {
    if (list->head == NULL) {
        printf("\n[Linked List] No drivers registered.\n");
        return;
    }

    printf("\n--- Available Drivers ---\n");
    printf("%-8s %-18s %-12s %-10s\n", "DriverID", "Name", "CurrentZone", "Trips");
    printf("--------------------------------------------------\n");

    int found = 0;
    DriverNode* temp = list->head;
    while (temp != NULL) {
        if (temp->isAvailable == 1) {
            printf("%-8d %-18s %-12d %-10d\n",
                   temp->driverId, temp->name, temp->currentZone, temp->totalTrips);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found) {
        printf("No drivers are currently available.\n");
    }
}

void displayDriverRotation(const DriverList* list) {
    if (list->head == NULL) {
        printf("\n[Linked List] Driver list is empty.\n");
        return;
    }

    printf("\n--- Driver Rotation Linked List ---\n");
    printf("%-8s %-18s %-12s %-12s %-8s %-10s\n",
           "DriverID", "Name", "Zone", "Status", "Trips", "Rotation");
    printf("------------------------------------------------------------------------\n");

    DriverNode* temp = list->head;
    while (temp != NULL) {
        const char* status = temp->isAvailable ? "Available" : "Busy";
        const char* marker = (temp == list->currentTurn) ? "<-- NEXT" : "";
        printf("%-8d %-18s %-12d %-12s %-8d %-10s\n",
               temp->driverId, temp->name, temp->currentZone, status, temp->totalTrips, marker);
        temp = temp->next;
    }
}

void freeDriverList(DriverList* list) {
    DriverNode* curr = list->head;
    while (curr != NULL) {
        DriverNode* nextNode = curr->next;
        free(curr);
        curr = nextNode;
    }
    list->head = NULL;
    list->tail = NULL;
    list->currentTurn = NULL;
    list->count = 0;
}
