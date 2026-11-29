// 739. Daily Temperatures
#include "common.h"

// 最小堆元素：(温度, 索引)，按温度排序，忠实还原 Python 里 heapq 的解法
typedef struct { int temp, idx; } HeapItem;

static void heapSwap(HeapItem* a, HeapItem* b) { HeapItem t = *a; *a = *b; *b = t; }

static void heappush(HeapItem* heap, int* hs, HeapItem x) {
    int i = (*hs)++;
    heap[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].temp <= heap[i].temp) break;
        heapSwap(&heap[p], &heap[i]);
        i = p;
    }
}

static HeapItem heappop(HeapItem* heap, int* hs) {
    HeapItem top = heap[0];
    heap[0] = heap[--(*hs)];
    int i = 0, n = *hs;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < n && heap[l].temp < heap[s].temp) s = l;
        if (r < n && heap[r].temp < heap[s].temp) s = r;
        if (s == i) break;
        heapSwap(&heap[s], &heap[i]);
        i = s;
    }
    return top;
}

int* dailyTemperatures(int* T, int TSize, int* returnSize) {
    // 结果数组，默认全部为 0（未升温的位置保持 0）
    int* res = (int*)calloc(TSize, sizeof(int));
    HeapItem* heap = (HeapItem*)malloc(sizeof(HeapItem) * TSize);  // 最小堆
    int hs = 0;

    for (int j = 0; j < TSize; j++) {   // 遍历温度列表
        int t = T[j];
        while (hs > 0 && heap[0].temp < t) {  // 堆顶温度小于当前温度时弹出
            HeapItem it = heappop(heap, &hs);
            res[it.idx] = j - it.idx;   // 计算等待天数并存储
        }
        HeapItem x; x.temp = t; x.idx = j;
        heappush(heap, &hs, x);         // 将当前温度及索引压入堆
    }

    free(heap);
    *returnSize = TSize;
    return res;
}
