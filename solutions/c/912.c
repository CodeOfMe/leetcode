// 912. Sort an Array
#include "common.h"

// 随机选枢轴做三路快排，对应 Python 里 random.choice + lt/eq/gt 分治
static void qsort3(int* a, int n) {
    if (n <= 1) return;
    int pivot = a[rand() % n];
    int lt = 0, i = 0, gt = n - 1;
    while (i <= gt) {
        if (a[i] < pivot) { int t = a[lt]; a[lt] = a[i]; a[i] = t; lt++; i++; }
        else if (a[i] > pivot) { int t = a[gt]; a[gt] = a[i]; a[i] = t; gt--; }
        else i++;
    }
    qsort3(a, lt);
    qsort3(a + gt + 1, n - gt - 1);
}

int* sortArray(int* nums, int numsSize, int* returnSize) {
    qsort3(nums, numsSize);
    *returnSize = numsSize;
    return nums;
}
