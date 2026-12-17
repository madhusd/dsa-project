#ifndef ARRAY_H
#define ARRAY_H

#define MAX_INTERVALS 24

/*
 * SurgeArray stores the number of ride requests in each time interval.
 * We use a fixed-size 1D array and a Sliding Window algorithm
 * to detect the peak-demand period in O(n) time.
 */
typedef struct {
    int requests[MAX_INTERVALS];
    char labels[MAX_INTERVALS][20];
    int count;
} SurgeArray;

/* Initializes the array with default intervals and sample demand data */
void initSurgeArray(SurgeArray* arr);

/* Increments demand count for a given interval index */
void recordDemand(SurgeArray* arr, int intervalIndex);

/* Sets demand count manually for a given interval index */
int updateIntervalDemand(SurgeArray* arr, int intervalIndex, int demandCount);

/* Displays all recorded intervals and their ride request counts */
void displayDemandIntervals(const SurgeArray* arr);

/*
 * Uses the Sliding Window technique to find the contiguous window
 * of size 'windowSize' with the highest total ride requests.
 */
void detectPeakDemand(const SurgeArray* arr, int windowSize);

#endif
