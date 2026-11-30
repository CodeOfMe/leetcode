// 307. Range Sum Query - Mutable
#include "common.h"

// 与 Python 一致：用数组下标表示的线段树，dfs 递归 build/update/query。
// tree 大小与 Python 相同：2*2^ceil(log2(n)) - 1。
typedef struct {
    long long* tree;
    int n;
} NumArray;

static int pow2ceil(int n) {
    int p = 1;
    while (p < n) p <<= 1;
    return p;
}

static void build(NumArray* o, int* nums, int node, int s, int e) {
    if (s == e) { o->tree[node] = nums[s]; return; }
    int m = (s + e) / 2;
    build(o, nums, 2 * node + 1, s, m);
    build(o, nums, 2 * node + 2, m + 1, e);
    o->tree[node] = o->tree[2 * node + 1] + o->tree[2 * node + 2];
}

NumArray* numArrayCreate(int* nums, int numsSize) {
    NumArray* obj = (NumArray*)malloc(sizeof(NumArray));
    obj->n = numsSize;
    if (numsSize > 0) {
        int p = pow2ceil(numsSize);
        int size = 2 * p - 1;
        obj->tree = (long long*)calloc(size, sizeof(long long));
        build(obj, nums, 0, 0, numsSize - 1);
    } else {
        obj->tree = NULL;
    }
    return obj;
}

static void upd(NumArray* o, int node, int s, int e, int idx, int val) {
    if (s == e) { o->tree[node] = val; return; }
    int m = (s + e) / 2;
    if (s <= idx && idx <= m) upd(o, 2 * node + 1, s, m, idx, val);
    else upd(o, 2 * node + 2, m + 1, e, idx, val);
    o->tree[node] = o->tree[2 * node + 1] + o->tree[2 * node + 2];
}

void numArrayUpdate(NumArray* obj, int i, int val) {
    upd(obj, 0, 0, obj->n - 1, i, val);
}

static long long qry(NumArray* o, int node, int s, int e, int l, int r) {
    if (r < s || l > e) return 0;
    if (l <= s && e <= r) return o->tree[node];
    int m = (s + e) / 2;
    return qry(o, 2 * node + 1, s, m, l, r) + qry(o, 2 * node + 2, m + 1, e, l, r);
}

int numArraySumRange(NumArray* obj, int i, int j) {
    return (int)qry(obj, 0, 0, obj->n - 1, i, j);
}

void numArrayFree(NumArray* obj) {
    free(obj->tree);
    free(obj);
}
