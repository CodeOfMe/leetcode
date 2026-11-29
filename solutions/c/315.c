// 315. Count of Smaller Numbers After Self
#include "common.h"

// Faithful port of the bisect solution: keep a sorted list r, insert from right to left,
// and the insertion position is the count of already-seen (right-side) values smaller than it. O(n^2).
int* countSmaller(int* nums, int numsSize, int* returnSize) {
    int* r = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));  // Sorted list of seen values
    int rlen = 0;

    // Traverse from back to front, keeping relative order during insertion sort
    for (int i = numsSize - 1; i >= 0; i--) {
        // bisect_left: find the insertion point of nums[i] in the sorted list
        int lo = 0, hi = rlen;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (r[mid] < nums[i]) lo = mid + 1; else hi = mid;
        }
        // bisect.insort: insert at that position (shift the tail right)
        for (int t = rlen; t > lo; t--) r[t] = r[t - 1];
        r[lo] = nums[i];
        rlen++;
        // The new position index is exactly the count of elements smaller than the current one
        nums[i] = lo;
    }
    free(r);

    int* res = (int*)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; i++) res[i] = nums[i];
    *returnSize = numsSize;
    return res;
}
