// 659. Split Array into Consecutive Subsequences
#include "common.h"

// ---- 小整数哈希表（模拟 Python 的 collections.defaultdict(int)）----
// 关键语义：访问不存在的键会插入并默认 0（defaultdict 行为），
// 因此 "num-1 not in last" 是判断键是否存在，"not last[num-1]" 是判断值为 0。
typedef struct { int key; int val; int used; } MEntry;
typedef struct { MEntry* data; int cap; int size; } Map;

static void map_init(Map* m) { m->cap = 16; m->size = 0; m->data = (MEntry*)calloc(m->cap, sizeof(MEntry)); }
static void map_free(Map* m) { free(m->data); }

static unsigned mhash(int k, int cap) {
    unsigned h = (unsigned)k * 2654435761u;
    return h & (unsigned)(cap - 1);
}

// 返回键所在槽下标，不存在返回 -1
static int map_find(Map* m, int key) {
    int i = (int)mhash(key, m->cap);
    while (m->data[i].used) {
        if (m->data[i].key == key) return i;
        i = (i + 1) & (m->cap - 1);
    }
    return -1;
}

static void map_grow(Map* m) {
    int oldcap = m->cap;
    MEntry* old = m->data;
    m->cap *= 2;
    m->data = (MEntry*)calloc(m->cap, sizeof(MEntry));
    m->size = 0;
    for (int j = 0; j < oldcap; j++) {
        if (old[j].used) {
            int i = (int)mhash(old[j].key, m->cap);
            while (m->data[i].used) i = (i + 1) & (m->cap - 1);
            m->data[i] = old[j];
            m->size++;
        }
    }
    free(old);
}

// 模拟 last[key] += delta：不存在则先插入默认 0，再加 delta
static void map_add(Map* m, int key, int delta) {
    if (m->size * 2 >= m->cap) map_grow(m);
    int i = (int)mhash(key, m->cap);
    while (m->data[i].used) {
        if (m->data[i].key == key) { m->data[i].val += delta; return; }
        i = (i + 1) & (m->cap - 1);
    }
    m->data[i].used = 1;
    m->data[i].key = key;
    m->data[i].val = delta;
    m->size++;
}

static bool map_contains(Map* m, int key) { return map_find(m, key) >= 0; }
static int map_get(Map* m, int key) { int i = map_find(m, key); return i >= 0 ? m->data[i].val : 0; }

// ---- 小顶堆，元素为 (n, l)，按元组字典序比较（先比 n 再比 l）----
typedef struct { int n; int l; } HeapItem;

static bool heap_less(HeapItem a, HeapItem b) {
    if (a.n != b.n) return a.n < b.n;
    return a.l < b.l;
}

static void heap_push(HeapItem** h, int* sz, int* cap, HeapItem it) {
    if (*sz == *cap) { *cap *= 2; *h = (HeapItem*)realloc(*h, sizeof(HeapItem) * *cap); }
    int i = (*sz)++;
    (*h)[i] = it;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap_less((*h)[i], (*h)[p])) {
            HeapItem t = (*h)[i]; (*h)[i] = (*h)[p]; (*h)[p] = t;
            i = p;
        } else break;
    }
}

static HeapItem heap_pop(HeapItem** h, int* sz) {
    HeapItem top = (*h)[0];
    (*h)[0] = (*h)[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < *sz && heap_less((*h)[l], (*h)[best])) best = l;
        if (r < *sz && heap_less((*h)[r], (*h)[best])) best = r;
        if (best == i) break;
        HeapItem t = (*h)[i]; (*h)[i] = (*h)[best]; (*h)[best] = t;
        i = best;
    }
    return top;
}

bool isPossible(int* nums, int numsSize) {
    HeapItem* heap = (HeapItem*)malloc(sizeof(HeapItem) * 16);
    int hsz = 0, hcap = 16;
    Map last; map_init(&last);

    for (int idx = 0; idx < numsSize; idx++) {
        int num = nums[idx];
        map_add(&last, num, 1); // last[num] += 1

        if (hsz > 0 && heap[0].n <= num - 1) {
            if (heap[0].n < num - 1) {
                free(heap); map_free(&last);
                return false;
            } else {
                map_add(&last, num - 1, -1); // last[num-1] -= 1
                HeapItem top = heap_pop(&heap, &hsz); // n, l = heappop(heap)
                if (top.l == -1) {
                    heap_push(&heap, &hsz, &hcap, (HeapItem){num, -2}); // 已结束，标记 -2
                } else {
                    heap_push(&heap, &hsz, &hcap, (HeapItem){top.n + 1, top.l - 1});
                }
            }
        } else if (!map_contains(&last, num - 1) || map_get(&last, num - 1) == 0) {
            heap_push(&heap, &hsz, &hcap, (HeapItem){num, -1}); // 标记未使用状态
        } else {
            map_add(&last, num - 1, -1);
        }
    }

    bool ok = (hsz == 0); // return not heap
    free(heap);
    map_free(&last);
    return ok;
}
