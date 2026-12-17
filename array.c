#include <stdio.h>
#include <string.h>
#include "array.h"

void initSurgeArray(SurgeArray* arr) {
    int sampleRequests[12] = {12, 18, 25, 42, 55, 48, 30, 22, 35, 60, 58, 28};
    const char* sampleLabels[12] = {
        "08:00-09:00", "09:00-10:00", "10:00-11:00", "11:00-12:00",
        "12:00-13:00", "13:00-14:00", "14:00-15:00", "15:00-16:00",
        "16:00-17:00", "17:00-18:00", "18:00-19:00", "19:00-20:00"
    };

    arr->count = 12;
    for (int i = 0; i < arr->count; i++) {
        arr->requests[i] = sampleRequests[i];
        strncpy(arr->labels[i], sampleLabels[i], sizeof(arr->labels[i]) - 1);
        arr->labels[i][sizeof(arr->labels[i]) - 1] = '\0';
    }
}

void recordDemand(SurgeArray* arr, int intervalIndex) {
    if (intervalIndex >= 0 && intervalIndex < arr->count) {
        arr->requests[intervalIndex]++;
    }
}

int updateIntervalDemand(SurgeArray* arr, int intervalIndex, int demandCount) {
    if (intervalIndex < 0 || intervalIndex >= arr->count || demandCount < 0) {
        return 0;
    }
    arr->requests[intervalIndex] = demandCount;
    return 1;
}

void displayDemandIntervals(const SurgeArray* arr) {
    if (arr->count == 0) {
        printf("\n[Array] No time interval data available.\n");
        return;
    }

    printf("\n--- Ride Demand by Time Interval (Array) ---\n");
    printf("%-6s %-15s %-10s\n", "Index", "Time Slot", "Requests");
    printf("-----------------------------------\n");
    for (int i = 0; i < arr->count; i++) {
        printf("%-6d %-15s %-10d\n", i, arr->labels[i], arr->requests[i]);
    }
}

void detectPeakDemand(const SurgeArray* arr, int windowSize) {
    if (arr->count == 0) {
        printf("\n[Error] Demand array is empty.\n");
        return;
    }
    if (windowSize <= 0 || windowSize > arr->count) {
        printf("\n[Error] Invalid window size. Enter a value between 1 and %d.\n", arr->count);
        return;
    }

    /* Step 1: Compute sum of the first window of size 'windowSize' */
    int currentWindowSum = 0;
    for (int i = 0; i < windowSize; i++) {
        currentWindowSum += arr->requests[i];
    }

    int maxSum = currentWindowSum;
    int bestStartIndex = 0;

    /*
     * Step 2: Slide the window one step at a time from index 'windowSize' to 'count - 1'.
     * Add the incoming element on the right and subtract the outgoing element on the left.
     */
    for (int i = windowSize; i < arr->count; i++) {
        currentWindowSum += arr->requests[i] - arr->requests[i - windowSize];
        if (currentWindowSum > maxSum) {
            maxSum = currentWindowSum;
            bestStartIndex = i - windowSize + 1;
        }
    }

    double averagePerSlot = (double)maxSum / windowSize;
    double surgeMultiplier = 1.0;
    if (averagePerSlot >= 50.0) {
        surgeMultiplier = 2.0;
    } else if (averagePerSlot >= 35.0) {
        surgeMultiplier = 1.5;
    } else if (averagePerSlot >= 20.0) {
        surgeMultiplier = 1.2;
    }

    printf("\n=== Surge Demand Detection (Sliding Window, k = %d) ===\n", windowSize);
    printf("Peak Demand Window : %s to %s (indices %d..%d)\n",
           arr->labels[bestStartIndex],
           arr->labels[bestStartIndex + windowSize - 1],
           bestStartIndex,
           bestStartIndex + windowSize - 1);
    printf("Total Requests     : %d (Avg: %.2f requests/slot)\n", maxSum, averagePerSlot);
    printf("Suggested Surge    : %.1fx pricing\n", surgeMultiplier);
}
