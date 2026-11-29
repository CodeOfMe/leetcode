// 703. Kth Largest Element in a Stream
#include "common.h"

// 用小顶堆维护前 k 大的元素，堆顶即第 k 大
typedef struct {
    int* pool;
    int size;
    int k;
} KthLargest;

// 下沉操作，维护小顶堆性质
static void siftDown(int* a, int i, int n) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < n && a[l] < a[s]) s = l;
        if (r < n && a[r] < a[s]) s = r;
        if (s == i) break;
        int t = a[i]; a[i] = a[s]; a[s] = t;
        i = s;
    }
}

static void siftUp(int* a, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (a[i] < a[p]) { int t = a[i]; a[i] = a[p]; a[p] = t; i = p; }
        else break;
    }
}

KthLargest* kthLargestCreate(int k, int* nums, int numsSize) {
    KthLargest* obj = (KthLargest*)malloc(sizeof(KthLargest));
    obj->k = k;
    int cap = k > numsSize ? k : numsSize;
    obj->pool = (int*)malloc(sizeof(int) * (cap + 1));
    int n = numsSize;
    for (int i = 0; i < numsSize; i++) obj->pool[i] = nums[i];
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(obj->pool, i, n);
    // 弹出最小值直到只剩 k 个
    while (n > k) { obj->pool[0] = obj->pool[n - 1]; n--; siftDown(obj->pool, 0, n); }
    obj->size = n;
    return obj;
}

int kthLargestAdd(KthLargest* obj, int val) {
    if (obj->size < obj->k) {
        obj->pool[obj->size] = val;
        siftUp(obj->pool, obj->size);
        obj->size++;
    } else if (val > obj->pool[0]) {
        obj->pool[0] = val;
        siftDown(obj->pool, 0, obj->size);
    }
    return obj->pool[0];
}

void kthLargestFree(KthLargest* obj) {
    free(obj->pool);
    free(obj);
}
