// 295. Find Median from Data Stream
#include "common.h"

// Binary heap helpers. heapMin keeps the smallest at the top, heapMax the largest.
typedef struct {
    int* a;
    int size, cap;
    int isMax;     // 0 = min-heap, 1 = max-heap
} Heap;

static void heapInit(Heap* h, int isMax) {
    h->cap = 16;
    h->a = (int*)malloc(sizeof(int) * h->cap);
    h->size = 0;
    h->isMax = isMax;
}
static void heapFree(Heap* h) { free(h->a); h->a = NULL; h->size = 0; }

static void heapUp(Heap* h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        int better = h->isMax ? (h->a[i] > h->a[p]) : (h->a[i] < h->a[p]);
        if (!better) break;
        int t = h->a[i]; h->a[i] = h->a[p]; h->a[p] = t;
        i = p;
    }
}
static void heapDown(Heap* h, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < h->size) {
            if (h->isMax ? (h->a[l] > h->a[best]) : (h->a[l] < h->a[best])) best = l;
        }
        if (r < h->size) {
            if (h->isMax ? (h->a[r] > h->a[best]) : (h->a[r] < h->a[best])) best = r;
        }
        if (best == i) break;
        int t = h->a[i]; h->a[i] = h->a[best]; h->a[best] = t;
        i = best;
    }
}
static void heapPush(Heap* h, int x) {
    if (h->size == h->cap) { h->cap *= 2; h->a = (int*)realloc(h->a, sizeof(int) * h->cap); }
    h->a[h->size] = x;
    heapUp(h, h->size);
    h->size++;
}
// push then immediately pop the top, returning the value that came out
static int heapPushPop(Heap* h, int x) {
    if (h->size == 0) return x;
    int better = h->isMax ? (x > h->a[0]) : (x < h->a[0]);
    if (!better) return x;          // new value is the top, it gets popped back out
    int top = h->a[0];
    h->a[0] = x;
    heapDown(h, 0);
    return top;
}

typedef struct {
    Heap l;        // max-heap (Python's self.l holds negated values, i.e. a max-heap of originals)
    Heap r;        // min-heap
    int m[2];      // median buffer: holds 1 or 2 values
    int mlen;
} MedianFinder;

MedianFinder* medianFinderCreate() {
    MedianFinder* o = (MedianFinder*)malloc(sizeof(MedianFinder));
    heapInit(&o->l, 1);   // max-heap
    heapInit(&o->r, 0);   // min-heap
    o->mlen = 0;
    return o;
}

void medianFinderAddNum(MedianFinder* obj, int num) {
    // Initialize the data structure to store the left/right parts and the median value(s)
    if (obj->mlen == 0) {
        // If the median buffer is empty, just add the first number
        obj->m[0] = num; obj->mlen = 1;
    } else if (obj->mlen == 1) {    // If the median buffer has one element
        int m0 = obj->m[0];
        if (num >= m0) {
            // New number >= current median: put it through the right min-heap
            obj->m[0] = m0; obj->m[1] = heapPushPop(&obj->r, num); obj->mlen = 2;
        } else {
            // New number < current median: adjust the heap and update the median
            obj->m[0] = heapPushPop(&obj->l, num); obj->m[1] = m0; obj->mlen = 2;
        }
    } else {                        // If the median buffer has two elements
        int m1 = obj->m[0], m2 = obj->m[1];
        if (num >= m2) {
            // New number >= the second median
            heapPush(&obj->r, num);
            heapPush(&obj->l, m1);
            obj->m[0] = m2; obj->mlen = 1;
        } else if (num <= m1) {
            // New number < the first median
            heapPush(&obj->l, num);
            heapPush(&obj->r, m2);
            obj->m[0] = m1; obj->mlen = 1;
        } else {
            // New number lies between the two medians: adjust both heaps and update the median
            heapPush(&obj->l, m1);
            heapPush(&obj->r, m2);
            obj->m[0] = num; obj->mlen = 1;
        }
    }
}

double medianFinderFindMedian(MedianFinder* obj) {
    // Compute the average of the current median buffer as the median
    double s = 0;
    for (int i = 0; i < obj->mlen; i++) s += obj->m[i];
    return s / obj->mlen;
}

void medianFinderFree(MedianFinder* obj) {
    heapFree(&obj->l);
    heapFree(&obj->r);
    free(obj);
}
