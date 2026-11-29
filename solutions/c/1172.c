// 1172. Dinner Plate Stacks
#include "common.h"

// 仿 Python：l 为可 push 栈索引的最小堆，r 为可 pop 最大索引（存负数模拟最小堆）。
// stacks 用指针数组，每个栈是动态 int 数组。
typedef struct { int* data; int size; int cap; } Stack;

// 简单二叉堆（最小堆），int 元素
typedef struct { int* h; int n; int cap; } Heap;
static void heap_init(Heap* hp) { hp->h = NULL; hp->n = 0; hp->cap = 0; }
static void heap_swap(Heap* hp, int a, int b) { int t = hp->h[a]; hp->h[a] = hp->h[b]; hp->h[b] = t; }
static void heap_push(Heap* hp, int v) {
    if (hp->n == hp->cap) { hp->cap = hp->cap ? hp->cap * 2 : 8; hp->h = (int*)realloc(hp->h, sizeof(int) * hp->cap); }
    int i = hp->n++;
    hp->h[i] = v;
    while (i > 0) { int p = (i - 1) / 2; if (hp->h[p] <= hp->h[i]) break; heap_swap(hp, p, i); i = p; }
}
static int heap_top(Heap* hp) { return hp->h[0]; }
static void heap_pop(Heap* hp) {
    hp->h[0] = hp->h[hp->n - 1]; hp->n--;
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < hp->n && hp->h[l] < hp->h[s]) s = l;
        if (r < hp->n && hp->h[r] < hp->h[s]) s = r;
        if (s == i) break;
        heap_swap(hp, s, i); i = s;
    }
}
static int heap_empty(Heap* hp) { return hp->n == 0; }

typedef struct {
    int c;
    Stack* stacks; int ns; int scap;
    Heap l, r;
} DinnerPlates;

DinnerPlates* dinnerPlatesCreate(int capacity) {
    DinnerPlates* o = (DinnerPlates*)malloc(sizeof(DinnerPlates));
    o->c = capacity;
    o->scap = 8; o->ns = 0;
    o->stacks = (Stack*)malloc(sizeof(Stack) * o->scap);
    heap_init(&o->l); heap_init(&o->r);
    return o;
}

static Stack* ensure_stack(DinnerPlates* o, int idx) {
    if (idx >= o->scap) {
        while (idx >= o->scap) o->scap *= 2;
        o->stacks = (Stack*)realloc(o->stacks, sizeof(Stack) * o->scap);
    }
    return &o->stacks[idx];
}

static void add_new_stack(DinnerPlates* o, int val) {
    int idx = o->ns++;
    Stack* s = ensure_stack(o, idx);
    s->cap = 4; s->size = 1; s->data = (int*)malloc(sizeof(int) * 4); s->data[0] = val;
}

void dinnerPlatesPush(DinnerPlates* o, int val) {
    if (heap_empty(&o->l)) {
        while (!heap_empty(&o->r) && o->stacks[-heap_top(&o->r)].size == 0) heap_pop(&o->r);
        int i = heap_empty(&o->r) ? 0 : -heap_top(&o->r) + 1;
        add_new_stack(o, val);
        heap_push(&o->r, -i);
        if (o->stacks[i].size < o->c) heap_push(&o->l, i);
    } else {
        int i = heap_top(&o->l);
        if (o->stacks[i].size == 0) heap_push(&o->r, -i);
        Stack* s = &o->stacks[i];
        if (s->size == s->cap) { s->cap *= 2; s->data = (int*)realloc(s->data, sizeof(int) * s->cap); }
        s->data[s->size++] = val;
        if (s->size == o->c) heap_pop(&o->l);
    }
}

int dinnerPlatesPopAtStack(DinnerPlates* o, int index) {
    if (index < o->ns && o->stacks[index].size > 0) {
        Stack* s = &o->stacks[index];
        int ret = s->data[--s->size];
        if (s->size == o->c - 1) heap_push(&o->l, index);
        return ret;
    }
    return -1;
}

int dinnerPlatesPop(DinnerPlates* o) {
    while (!heap_empty(&o->r) && o->stacks[-heap_top(&o->r)].size == 0) heap_pop(&o->r);
    if (heap_empty(&o->r)) return -1;
    return dinnerPlatesPopAtStack(o, -heap_top(&o->r));
}

void dinnerPlatesFree(DinnerPlates* o) {
    for (int i = 0; i < o->ns; i++) free(o->stacks[i].data);
    free(o->stacks); free(o->l.h); free(o->r.h); free(o);
}
