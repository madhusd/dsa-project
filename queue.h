#ifndef QUEUE_H
#define QUEUE_H

#define MAX_REQUESTS 10

/* Represents an incoming ride request from a passenger */
typedef struct {
    int requestId;
    char passengerName[50];
    int pickupZone;
    int dropZone;
    int timeSlot;
} RideRequest;

/*
 * CircularQueue manages pending ride requests in FIFO order.
 * Using modulo arithmetic wraps 'front' and 'rear' back to index 0
 * so array space is reused without shifting elements.
 */
typedef struct {
    RideRequest items[MAX_REQUESTS];
    int front;
    int rear;
    int count;
} CircularQueue;

/* Initializes an empty circular queue */
void initQueue(CircularQueue* q);

/* Returns 1 if queue is empty, 0 otherwise */
int isQueueEmpty(const CircularQueue* q);

/* Returns 1 if queue is full, 0 otherwise */
int isQueueFull(const CircularQueue* q);

/* Adds a ride request to the rear of the circular queue */
int enqueueRequest(CircularQueue* q, RideRequest req);

/* Removes and outputs the front ride request from the circular queue */
int dequeueRequest(CircularQueue* q, RideRequest* outReq);

/* Displays all pending ride requests in FIFO order */
void displayQueue(const CircularQueue* q);

#endif
