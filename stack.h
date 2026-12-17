#ifndef STACK_H
#define STACK_H

#define MAX_TRIPS 20

/* Stores complete details of an assigned trip so it can be undone */
typedef struct {
    int tripId;
    int requestId;
    char passengerName[50];
    int driverId;
    char driverName[50];
    int driverPrevZone;
    int pickupZone;
    int dropZone;
    int pickupDistance;
    int tripDistance;
} TripRecord;

/*
 * TripStack stores trip assignments in LIFO (Last-In, First-Out) order.
 * PUSH saves each new trip assignment, and POP undoes the latest trip.
 */
typedef struct {
    TripRecord items[MAX_TRIPS];
    int top;
} TripStack;

/* Initializes an empty stack */
void initStack(TripStack* s);

/* Returns 1 if stack is empty, 0 otherwise */
int isStackEmpty(const TripStack* s);

/* Returns 1 if stack is full, 0 otherwise */
int isStackFull(const TripStack* s);

/* PUSH: Saves a trip assignment onto the top of the stack */
int pushTrip(TripStack* s, TripRecord trip);

/* POP: Removes and returns the latest trip assignment from the stack */
int popTrip(TripStack* s, TripRecord* outTrip);

/* PEEK: Reads the latest trip without removing it */
int peekTrip(const TripStack* s, TripRecord* outTrip);

/* Displays all trip assignments currently on the stack */
void displayTripHistory(const TripStack* s);

#endif
