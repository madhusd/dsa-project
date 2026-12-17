#include <stdio.h>
#include "stack.h"

void initStack(TripStack* s) {
    s->top = -1;
}

int isStackEmpty(const TripStack* s) {
    return s->top == -1;
}

int isStackFull(const TripStack* s) {
    return s->top == MAX_TRIPS - 1;
}

int pushTrip(TripStack* s, TripRecord trip) {
    if (isStackFull(s)) {
        return 0;
    }
    s->top++;
    s->items[s->top] = trip;
    return 1;
}

int popTrip(TripStack* s, TripRecord* outTrip) {
    if (isStackEmpty(s)) {
        return 0;
    }
    *outTrip = s->items[s->top];
    s->top--;
    return 1;
}

int peekTrip(const TripStack* s, TripRecord* outTrip) {
    if (isStackEmpty(s)) {
        return 0;
    }
    *outTrip = s->items[s->top];
    return 1;
}

void displayTripHistory(const TripStack* s) {
    if (isStackEmpty(s)) {
        printf("\n[Stack] No trip assignments recorded yet.\n");
        return;
    }

    printf("\n--- Trip Assignment Stack (Top to Bottom, size=%d) ---\n", s->top + 1);
    printf("%-7s %-7s %-14s %-15s %-12s %-10s %-10s\n",
           "TripID", "ReqID", "Passenger", "Driver", "Pickup->Drop", "PickupKm", "TripKm");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = s->top; i >= 0; i--) {
        TripRecord t = s->items[i];
        char routeBuf[24];
        snprintf(routeBuf, sizeof(routeBuf), "%d -> %d", t.pickupZone, t.dropZone);
        printf("%-7d %-7d %-14s %-15s %-12s %-10d %-10d\n",
               t.tripId, t.requestId, t.passengerName, t.driverName,
               routeBuf, t.pickupDistance, t.tripDistance);
    }
}
