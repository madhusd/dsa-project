#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#include "array.h"
#include "stack.h"
#include "queue.h"
#include "linkedlist.h"
#include "tree.h"
#include "graph.h"

/* Safely reads an integer from stdin and handles invalid non-numeric input */
static int readInt(const char* prompt, int* outVal) {
    char buffer[128];
    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }

    char* ptr = buffer;
    while (*ptr && isspace((unsigned char)*ptr)) {
        ptr++;
    }
    if (*ptr == '\0') {
        return 0;
    }

    char* endPtr = NULL;
    long val = strtol(ptr, &endPtr, 10);
    while (*endPtr && isspace((unsigned char)*endPtr)) {
        endPtr++;
    }
    if (*endPtr != '\0' || val < INT_MIN || val > INT_MAX) {
        return 0;
    }

    *outVal = (int)val;
    return 1;
}

/* Safely reads a non-empty string from stdin */
static int readString(const char* prompt, char* outBuf, size_t maxLen) {
    printf("%s", prompt);
    if (fgets(outBuf, (int)maxLen, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(outBuf);
    while (len > 0 && (outBuf[len - 1] == '\n' || outBuf[len - 1] == '\r')) {
        outBuf[--len] = '\0';
    }

    return len > 0;
}

/* Preloads realistic sample data so all 6 DSA modules work immediately */
static void loadSampleData(
    SurgeArray* surgeArr,
    CircularQueue* reqQueue,
    DriverList* driverList,
    ZoneNode** zoneRoot,
    RoadGraph* roadGraph,
    int* nextReqId
) {
    initSurgeArray(surgeArr);

    /* Insert zones in balanced order into the BST and register in Graph */
    struct {
        int id;
        const char* name;
    } sampleZones[] = {
        {104, "Downtown Central"},
        {102, "Airport Terminal"},
        {106, "Tech Park"},
        {101, "Railway Station"},
        {103, "University Campus"},
        {105, "Riverside Mall"}
    };

    int inserted = 0;
    for (int i = 0; i < 6; i++) {
        *zoneRoot = insertZone(*zoneRoot, sampleZones[i].id, sampleZones[i].name, &inserted);
        addGraphVertex(roadGraph, sampleZones[i].id);
    }

    /* Connect zones with weighted undirected roads (distances in km) */
    addRoad(roadGraph, 101, 102, 5);
    addRoad(roadGraph, 101, 103, 8);
    addRoad(roadGraph, 102, 103, 2);
    addRoad(roadGraph, 102, 104, 4);
    addRoad(roadGraph, 103, 105, 6);
    addRoad(roadGraph, 104, 105, 3);
    addRoad(roadGraph, 104, 106, 7);
    addRoad(roadGraph, 105, 106, 2);

    /* Add sample drivers to Linked List (Driver 202 starts Busy to show skipping) */
    addDriver(driverList, 201, "Aarav Sharma", 101, 1);
    addDriver(driverList, 202, "Priya Nair", 102, 0);
    addDriver(driverList, 203, "Rohan Verma", 104, 1);
    addDriver(driverList, 204, "Sneha Patel", 105, 1);

    /* Add two initial ride requests to Circular Queue */
    RideRequest r1 = {(*nextReqId)++, "Ananya Rao", 101, 106, 9};
    RideRequest r2 = {(*nextReqId)++, "Kabir Mehta", 103, 104, 10};
    enqueueRequest(reqQueue, r1);
    enqueueRequest(reqQueue, r2);
}

static void handleAddRideRequest(
    CircularQueue* reqQueue,
    const ZoneNode* zoneRoot,
    SurgeArray* surgeArr,
    int* nextReqId
) {
    if (isQueueFull(reqQueue)) {
        printf("\n[Queue Full] Cannot accept more requests (max capacity = %d).\n", MAX_REQUESTS);
        return;
    }

    RideRequest req;
    req.requestId = *nextReqId;

    if (!readString("Enter passenger name: ", req.passengerName, sizeof(req.passengerName))) {
        printf("[Error] Passenger name cannot be empty.\n");
        return;
    }

    if (!readInt("Enter Pickup Zone ID (e.g. 101-106): ", &req.pickupZone) ||
        searchZone((ZoneNode*)zoneRoot, req.pickupZone) == NULL) {
        printf("[Error] Invalid or unknown Pickup Zone ID. Check zones in option 10.\n");
        return;
    }

    if (!readInt("Enter Drop Zone ID (e.g. 101-106): ", &req.dropZone) ||
        searchZone((ZoneNode*)zoneRoot, req.dropZone) == NULL) {
        printf("[Error] Invalid or unknown Drop Zone ID. Check zones in option 10.\n");
        return;
    }

    if (req.pickupZone == req.dropZone) {
        printf("[Error] Pickup and Drop zones cannot be the same.\n");
        return;
    }

    printf("Enter Time Slot index (0 to %d, e.g. 9 for 17:00-18:00): ", surgeArr->count - 1);
    if (!readInt("", &req.timeSlot) || req.timeSlot < 0 || req.timeSlot >= surgeArr->count) {
        printf("[Error] Invalid time slot index.\n");
        return;
    }

    if (enqueueRequest(reqQueue, req)) {
        (*nextReqId)++;
        recordDemand(surgeArr, req.timeSlot);
        printf("\n[Success] Ride Request #%d added to Circular Queue for %s (Zone %d -> %d).\n",
               req.requestId, req.passengerName, req.pickupZone, req.dropZone);
    } else {
        printf("\n[Error] Failed to enqueue ride request.\n");
    }
}

static void handleAssignDriver(
    CircularQueue* reqQueue,
    DriverList* driverList,
    TripStack* tripStack,
    const RoadGraph* roadGraph,
    int* nextTripId
) {
    if (isQueueEmpty(reqQueue)) {
        printf("\n[Queue Empty] No pending ride requests to assign.\n");
        return;
    }
    if (isStackFull(tripStack)) {
        printf("\n[Stack Full] Trip history stack is full. Rollback or clear before assigning more.\n");
        return;
    }

    /* Peek/check availability before removing request from queue */
    RideRequest req;
    int prevZone = 0;
    DriverNode* assigned = assignNextAvailableDriver(driverList, 0, &prevZone);
    if (assigned == NULL) {
        printf("\n[Unavailable] No available drivers right now. Rollback a trip or try later.\n");
        return;
    }

    /* Dequeue the oldest request in FIFO order */
    dequeueRequest(reqQueue, &req);

    /* Update driver's destination zone after ride completion/assignment */
    assigned->currentZone = req.dropZone;

    /* Compute shortest pickup distance (Driver's prevZone -> PickupZone) and trip distance */
    int pickupDist = findShortestRoute(roadGraph, prevZone, req.pickupZone, 0);
    int tripDist = findShortestRoute(roadGraph, req.pickupZone, req.dropZone, 0);

    TripRecord trip;
    trip.tripId = (*nextTripId)++;
    trip.requestId = req.requestId;
    strncpy(trip.passengerName, req.passengerName, sizeof(trip.passengerName) - 1);
    trip.passengerName[sizeof(trip.passengerName) - 1] = '\0';
    trip.driverId = assigned->driverId;
    strncpy(trip.driverName, assigned->name, sizeof(trip.driverName) - 1);
    trip.driverName[sizeof(trip.driverName) - 1] = '\0';
    trip.driverPrevZone = prevZone;
    trip.pickupZone = req.pickupZone;
    trip.dropZone = req.dropZone;
    trip.pickupDistance = (pickupDist >= 0) ? pickupDist : 0;
    trip.tripDistance = (tripDist >= 0) ? tripDist : 0;

    pushTrip(tripStack, trip);

    printf("\n=== Trip Assignment Successful ===\n");
    printf("Trip ID          : %d (Saved to Stack)\n", trip.tripId);
    printf("Ride Request ID  : %d (%s)\n", trip.requestId, trip.passengerName);
    printf("Assigned Driver  : %s (ID: %d, moved from Zone %d -> Drop Zone %d)\n",
           trip.driverName, trip.driverId, prevZone, trip.dropZone);
    printf("Pickup Route     : Zone %d -> Zone %d (Shortest distance: %d km)\n",
           prevZone, req.pickupZone, trip.pickupDistance);
    printf("Trip Route       : Zone %d -> Zone %d (Shortest distance: %d km)\n",
           req.pickupZone, req.dropZone, trip.tripDistance);
}

static void handleRollbackTrip(TripStack* tripStack, DriverList* driverList) {
    if (isStackEmpty(tripStack)) {
        printf("\n[Stack Empty] No trip assignments to roll back.\n");
        return;
    }

    TripRecord undone;
    if (popTrip(tripStack, &undone)) {
        int restored = restoreDriverAvailability(driverList, undone.driverId, undone.driverPrevZone);
        printf("\n=== Trip Rollback Completed (Stack POP) ===\n");
        printf("Rolled Back Trip : #%d (Request #%d - %s)\n",
               undone.tripId, undone.requestId, undone.passengerName);
        if (restored) {
            printf("Driver Restored  : %s (ID: %d) is now Available at Zone %d.\n",
                   undone.driverName, undone.driverId, undone.driverPrevZone);
        } else {
            printf("[Warning] Driver ID %d not found in driver list.\n", undone.driverId);
        }
    }
}

static void handleSurgeDetection(SurgeArray* surgeArr) {
    displayDemandIntervals(surgeArr);
    int windowSize = 0;
    if (!readInt("\nEnter sliding window size k (e.g. 3): ", &windowSize)) {
        printf("[Error] Invalid window size input.\n");
        return;
    }
    detectPeakDemand(surgeArr, windowSize);
}

static void handleInsertZone(ZoneNode** zoneRoot, RoadGraph* roadGraph) {
    int zoneId = 0;
    char zoneName[50];

    if (!readInt("Enter new Zone ID (positive integer): ", &zoneId) || zoneId <= 0) {
        printf("[Error] Invalid Zone ID.\n");
        return;
    }
    if (!readString("Enter Zone Name: ", zoneName, sizeof(zoneName))) {
        printf("[Error] Zone name cannot be empty.\n");
        return;
    }

    int inserted = 0;
    *zoneRoot = insertZone(*zoneRoot, zoneId, zoneName, &inserted);
    if (!inserted) {
        printf("\n[BST] Zone ID %d already exists or allocation failed.\n", zoneId);
        return;
    }

    if (addGraphVertex(roadGraph, zoneId)) {
        printf("\n[Success] Zone %d (%s) inserted into BST and Road Graph.\n", zoneId, zoneName);
    } else {
        printf("\n[BST] Zone %d inserted into BST, but Road Graph reached max capacity (%d).\n",
               zoneId, MAX_ZONES);
    }
}

static void handleSearchAndListZones(const ZoneNode* zoneRoot) {
    printf("\n--- All Geographical Zones (BST Inorder Traversal) ---\n");
    if (zoneRoot == NULL) {
        printf("  No zones registered.\n");
        return;
    }
    inorderZones(zoneRoot);

    int searchId = 0;
    if (!readInt("\nEnter Zone ID to search in BST: ", &searchId)) {
        printf("[Error] Invalid Zone ID.\n");
        return;
    }

    ZoneNode* found = searchZone((ZoneNode*)zoneRoot, searchId);
    if (found != NULL) {
        printf("[BST Search Hit] Zone ID %d -> %s\n", found->zoneId, found->zoneName);
    } else {
        printf("[BST Search Miss] Zone ID %d not found.\n", searchId);
    }
}

static void handleShortestRoute(const RoadGraph* roadGraph) {
    displayRoadNetwork(roadGraph);

    int src = 0, dest = 0;
    if (!readInt("\nEnter Start Zone ID: ", &src)) {
        printf("[Error] Invalid Start Zone ID.\n");
        return;
    }
    if (!readInt("Enter Destination Zone ID: ", &dest)) {
        printf("[Error] Invalid Destination Zone ID.\n");
        return;
    }

    findShortestRoute(roadGraph, src, dest, 1);
}

static void handleAddRoad(RoadGraph* roadGraph) {
    int z1 = 0, z2 = 0, dist = 0;
    if (!readInt("Enter first Zone ID: ", &z1) ||
        !readInt("Enter second Zone ID: ", &z2) ||
        !readInt("Enter road distance (km > 0): ", &dist)) {
        printf("[Error] Invalid numeric input.\n");
        return;
    }

    if (addRoad(roadGraph, z1, z2, dist)) {
        printf("\n[Graph] Added undirected road: Zone %d <---> Zone %d (%d km)\n", z1, z2, dist);
    } else {
        printf("\n[Error] Could not add road. Ensure both Zone IDs exist, differ, and distance > 0.\n");
    }
}

static void printMenu(void) {
    printf("\n====================================================\n");
    printf("      RIDE-SHARING DISPATCH SYSTEM (C + DSA)        \n");
    printf("====================================================\n");
    printf(" 1. Add Ride Request                 [Circular Queue]\n");
    printf(" 2. View Pending Ride Requests       [Circular Queue]\n");
    printf(" 3. Display Available Drivers        [Linked List]\n");
    printf(" 4. Display Driver Rotation          [Linked List]\n");
    printf(" 5. Assign Driver to Next Request    [Queue+LL+Stack+Graph]\n");
    printf(" 6. View Trip Assignment History     [Stack]\n");
    printf(" 7. Rollback Latest Trip Assignment  [Stack POP]\n");
    printf(" 8. Detect Peak Ride Demand          [Array+Sliding Window]\n");
    printf(" 9. Insert Geographical Zone         [BST + Graph]\n");
    printf("10. Search & List Geographical Zones [BST]\n");
    printf("11. Find Shortest Pickup Route       [Graph + Dijkstra]\n");
    printf("12. Add Road Between Zones           [Graph Edge]\n");
    printf(" 0. Exit\n");
    printf("====================================================\n");
}

int main(void) {
    SurgeArray surgeArr;
    CircularQueue reqQueue;
    DriverList driverList;
    TripStack tripStack;
    ZoneNode* zoneRoot = NULL;
    RoadGraph roadGraph;

    initQueue(&reqQueue);
    initDriverList(&driverList);
    initStack(&tripStack);
    initGraph(&roadGraph);

    int nextReqId = 1001;
    int nextTripId = 5001;
    loadSampleData(&surgeArr, &reqQueue, &driverList, &zoneRoot, &roadGraph, &nextReqId);

    printf("Sample data loaded (6 zones, 8 roads, 4 drivers, 2 pending requests, 12 demand slots).\n");

    int choice = -1;
    while (1) {
        printMenu();
        if (!readInt("Enter your choice: ", &choice)) {
            printf("[Error] Invalid input. Please enter a menu number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                handleAddRideRequest(&reqQueue, zoneRoot, &surgeArr, &nextReqId);
                break;
            case 2:
                displayQueue(&reqQueue);
                break;
            case 3:
                displayAvailableDrivers(&driverList);
                break;
            case 4:
                displayDriverRotation(&driverList);
                break;
            case 5:
                handleAssignDriver(&reqQueue, &driverList, &tripStack, &roadGraph, &nextTripId);
                break;
            case 6:
                displayTripHistory(&tripStack);
                break;
            case 7:
                handleRollbackTrip(&tripStack, &driverList);
                break;
            case 8:
                handleSurgeDetection(&surgeArr);
                break;
            case 9:
                handleInsertZone(&zoneRoot, &roadGraph);
                break;
            case 10:
                handleSearchAndListZones(zoneRoot);
                break;
            case 11:
                handleShortestRoute(&roadGraph);
                break;
            case 12:
                handleAddRoad(&roadGraph);
                break;
            case 0:
                freeDriverList(&driverList);
                freeZones(zoneRoot);
                printf("\nMemory cleaned up. Exiting Ride-Sharing Dispatch System.\n");
                return 0;
            default:
                printf("[Error] Unknown option '%d'. Please choose 0-12.\n", choice);
                break;
        }
    }
}
