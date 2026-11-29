// 787. Cheapest Flights Within K Stops
#include "common.h"

// 邻接表
typedef struct { int to, price; } Edge;
static Edge* g_edges;
static int* g_head;
static int* g_next;

// 优先队列元素：价格、城市、剩余中转次数
typedef struct { int price, city, stop; } Item;
static Item* g_heap;
static int g_sz;
static int g_cap;

static void push(Item x) {
    if (g_sz == g_cap) {                 // 容量不足时扩容，忠实还原 Python 无上限堆
        g_cap *= 2;
        g_heap = (Item*)realloc(g_heap, sizeof(Item) * g_cap);
    }
    int i = g_sz++;
    g_heap[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (g_heap[p].price <= g_heap[i].price) break;
        Item t = g_heap[p]; g_heap[p] = g_heap[i]; g_heap[i] = t;
        i = p;
    }
}
static Item pop(void) {
    Item top = g_heap[0];
    g_heap[0] = g_heap[--g_sz];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < g_sz && g_heap[l].price < g_heap[s].price) s = l;
        if (r < g_sz && g_heap[r].price < g_heap[s].price) s = r;
        if (s == i) break;
        Item t = g_heap[s]; g_heap[s] = g_heap[i]; g_heap[i] = t;
        i = s;
    }
    return top;
}

// Dijkstra 风格优先队列搜索，返回不超过 K 次中转的最便宜票价，否则 -1
int findCheapestPrice(int n, int** flights, int flightsSize, int* flightsColSize, int src, int dst, int K) {
    (void)flightsColSize;
    g_head = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) g_head[i] = -1;
    g_edges = (Edge*)malloc(sizeof(Edge) * flightsSize);
    g_next = (int*)malloc(sizeof(int) * flightsSize);
    for (int i = 0; i < flightsSize; i++) {
        g_edges[i] = (Edge){ flights[i][1], flights[i][2] };
        g_next[i] = g_head[flights[i][0]];
        g_head[flights[i][0]] = i;
    }

    g_cap = flightsSize + 4;
    g_heap = (Item*)malloc(sizeof(Item) * g_cap);
    g_sz = 0;
    push((Item){ 0, src, K + 1 });          // 起点价格 0，K+1 次中转机会

    while (g_sz > 0) {
        Item cur = pop();
        if (cur.city == dst) {
            int ans = cur.price;
            free(g_head); free(g_edges); free(g_next); free(g_heap);
            return ans;
        } else if (cur.stop > 0) {
            for (int e = g_head[cur.city]; e != -1; e = g_next[e])
                push((Item){ cur.price + g_edges[e].price, g_edges[e].to, cur.stop - 1 });
        }
    }
    free(g_head); free(g_edges); free(g_next); free(g_heap);
    return -1;
}
