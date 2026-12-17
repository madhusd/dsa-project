#include <stdio.h>
#include "queue.h"

void initQueue(CircularQueue* q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isQueueEmpty(const CircularQueue* q) {
    return q->count == 0;
}

int isQueueFull(const CircularQueue* q) {
    return q->count == MAX_REQUESTS;
}

int enqueueRequest(CircularQueue* q, RideRequest req) {
    if (isQueueFull(q)) {
        return 0;
    }

    /* Circular increment: wraps around to 0 when rear reaches MAX_REQUESTS - 1 */
    q->rear = (q->rear + 1) % MAX_REQUESTS;
    q->items[q->rear] = req;
    q->count++;
    return 1;
}

int dequeueRequest(CircularQueue* q, RideRequest* outReq) {
    if (isQueueEmpty(q)) {
        return 0;
    }

    *outReq = q->items[q->front];
    /* Circular increment for front pointer */
    q->front = (q->front + 1) % MAX_REQUESTS;
    q->count--;
    return 1;
}

void displayQueue(const CircularQueue* q) {
    if (isQueueEmpty(q)) {
        printf("\n[Queue] Ride request queue is empty.\n");
        return;
    }

    printf("\n--- Pending Ride Requests (Circular Queue: count=%d, front=%d, rear=%d) ---\n",
           q->count, q->front, q->rear);
    printf("%-6s %-16s %-12s %-10s %-10s\n",
           "ReqID", "Passenger", "PickupZone", "DropZone", "TimeSlot");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < q->count; i++) {
        int idx = (q->front + i) % MAX_REQUESTS;
        RideRequest r = q->items[idx];
        printf("%-6d %-16s %-12d %-10d %-10d\n",
               r.requestId, r.passengerName, r.pickupZone, r.dropZone, r.timeSlot);
    }
}
