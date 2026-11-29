// 1146. Snapshot Array
#include "common.h"

// 每个位置存一串 (时间戳, 值) 记录，按时间戳递增。
// get 用二分定位 <= snap_id 的最后一条记录（对应 Python 的 bisect_left）。
typedef struct { int* ts; int* val; int n; int cap; } SnapCell;

typedef struct {
    int s;          // 当前快照序列号
    int length;
    SnapCell* arr;  // 每个位置一个 cell
} SnapshotArray;

static void cell_push(SnapCell* c, int t, int v) {
    if (c->n == c->cap) {
        c->cap = c->cap ? c->cap * 2 : 4;
        c->ts = (int*)realloc(c->ts, sizeof(int) * c->cap);
        c->val = (int*)realloc(c->val, sizeof(int) * c->cap);
    }
    c->ts[c->n] = t; c->val[c->n] = v; c->n++;
}

SnapshotArray* snapshotArrayCreate(int length) {
    SnapshotArray* o = (SnapshotArray*)malloc(sizeof(SnapshotArray));
    o->s = 0; o->length = length;
    o->arr = (SnapCell*)malloc(sizeof(SnapCell) * length);
    for (int i = 0; i < length; i++) {
        o->arr[i].ts = NULL; o->arr[i].val = NULL; o->arr[i].n = 0; o->arr[i].cap = 0;
        cell_push(&o->arr[i], 0, 0); // 初始 [0,0]
    }
    return o;
}

void snapshotArraySet(SnapshotArray* o, int index, int val) {
    SnapCell* c = &o->arr[index];
    if (o->s == c->ts[c->n - 1]) c->val[c->n - 1] = val; // 同快照时间戳则更新
    else cell_push(c, o->s, val);
}

int snapshotArraySnap(SnapshotArray* o) {
    o->s += 1;
    return o->s - 1;
}

int snapshotArrayGet(SnapshotArray* o, int index, int snap_id) {
    SnapCell* c = &o->arr[index];
    // bisect_left(c, snap_id)：第一个 ts >= snap_id 的位置
    int lo = 0, hi = c->n;
    while (lo < hi) { int m = (lo + hi) / 2; if (c->ts[m] < snap_id) lo = m + 1; else hi = m; }
    int i = lo;
    if (i < c->n && c->ts[i] > snap_id) i -= 1; // 实际值在前一个位置
    return c->val[i];
}

void snapshotArrayFree(SnapshotArray* o) {
    for (int i = 0; i < o->length; i++) { free(o->arr[i].ts); free(o->arr[i].val); }
    free(o->arr); free(o);
}
