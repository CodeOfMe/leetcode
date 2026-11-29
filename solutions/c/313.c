// 313. Super Ugly Number
#include "common.h"

// Faithful port of the heap-based solution: a min-heap stores candidate super ugly numbers,
// a hash set marks numbers already generated to avoid duplicates.
// Values may exceed int32 (Python uses big ints natively), so use long long throughout.

// ---- Minimal int64 min-heap ----
static long long* g_heap;
static int g_heapSize, g_heapCap;

static void heap_push(long long x) {
    if (g_heapSize == g_heapCap) {
        g_heapCap *= 2;
        g_heap = (long long*)realloc(g_heap, sizeof(long long) * g_heapCap);
    }
    int i = g_heapSize++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (g_heap[p] <= x) break;
        g_heap[i] = g_heap[p];
        i = p;
    }
    g_heap[i] = x;
}

static long long heap_pop(void) {
    long long top = g_heap[0];
    long long x = g_heap[--g_heapSize];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < g_heapSize && g_heap[l] < g_heap[m]) m = l;
        if (r < g_heapSize && g_heap[r] < g_heap[m]) m = r;
        if (m == i) break;
        g_heap[i] = g_heap[m];
        i = m;
    }
    if (g_heapSize > 0) g_heap[i] = x;
    return top;
}

// ---- Open-addressing int64 set (EMPTY sentinel; values are all positive) ----
#define EMPTY LLONG_MAX
static long long* g_set;
static size_t g_setCap, g_setSize;

static size_t ll_hash(long long x) {
    unsigned long long h = (unsigned long long)x;
    h ^= h >> 33; h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL;
    h ^= h >> 33;
    return (size_t)h;
}

static void set_insert(long long x) {
    if ((g_setSize + 1) * 10 >= g_setCap * 7) {   // Load factor exceeded, expand and rehash
        size_t newcap = g_setCap * 2;
        long long* nt = (long long*)malloc(sizeof(long long) * newcap);
        for (size_t i = 0; i < newcap; i++) nt[i] = EMPTY;
        for (size_t i = 0; i < g_setCap; i++) {
            if (g_set[i] == EMPTY) continue;
            size_t p = ll_hash(g_set[i]) & (newcap - 1);
            while (nt[p] != EMPTY) p = (p + 1) & (newcap - 1);
            nt[p] = g_set[i];
        }
        free(g_set);
        g_set = nt; g_setCap = newcap;
    }
    size_t p = ll_hash(x) & (g_setCap - 1);
    while (g_set[p] != EMPTY) { if (g_set[p] == x) return; p = (p + 1) & (g_setCap - 1); }
    g_set[p] = x; g_setSize++;
}

static int set_contains(long long x) {
    size_t p = ll_hash(x) & (g_setCap - 1);
    while (g_set[p] != EMPTY) { if (g_set[p] == x) return 1; p = (p + 1) & (g_setCap - 1); }
    return 0;
}

int nthSuperUglyNumber(int n, int* primes, int primesSize) {
    // Initialize the result (the first super ugly number is 1), the heap, and the used set
    g_heapCap = 1024;
    g_heap = (long long*)malloc(sizeof(long long) * g_heapCap);
    g_heapSize = 0;
    g_setCap = 1024; g_setSize = 0;
    g_set = (long long*)malloc(sizeof(long long) * g_setCap);
    for (size_t i = 0; i < g_setCap; i++) g_set[i] = EMPTY;

    long long num = 1;                    // arr = [1]
    // Compute from the second super ugly number up to the n-th
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < primesSize; j++) {
            long long new_num = (long long)primes[j] * num;  // Generate new candidates and add them to the heap
            if (!set_contains(new_num)) {
                heap_push(new_num);
                set_insert(new_num);
            }
        }
        num = heap_pop();                 // Pop the minimum as the current super ugly number
    }

    free(g_heap); free(g_set);
    return (int)num;                      // The last element is the n-th super ugly number
}
