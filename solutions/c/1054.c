// 1054. Distant Barcodes
#include "common.h"

// 统计每个条形码的频次，按 (频次, 值) 升序排序，展开成 ref 数组；
// 先填偶数下标（从 ref 尾部即高频开始），再填奇数下标。
typedef struct { int val, cnt; } Item;

static int cmpItem(const void* a, const void* b) {
    const Item* x = (const Item*)a;
    const Item* y = (const Item*)b;
    if (x->cnt != y->cnt) return x->cnt - y->cnt;
    return x->val - y->val;
}

int* rearrangeBarcodes(int* barcodes, int barcodesSize, int* returnSize) {
    // 统计频次：先用排序去重收集不同值
    int* tmp = (int*)malloc(sizeof(int) * barcodesSize);
    memcpy(tmp, barcodes, sizeof(int) * barcodesSize);
    // 简单插入排序 tmp
    for (int i = 1; i < barcodesSize; i++) {
        int v = tmp[i], j = i - 1;
        while (j >= 0 && tmp[j] > v) { tmp[j + 1] = tmp[j]; j--; }
        tmp[j + 1] = v;
    }
    Item* items = (Item*)malloc(sizeof(Item) * barcodesSize);
    int m = 0;
    for (int i = 0; i < barcodesSize; ) {
        int j = i;
        while (j < barcodesSize && tmp[j] == tmp[i]) j++;
        items[m].val = tmp[i]; items[m].cnt = j - i; m++;
        i = j;
    }
    free(tmp);

    // 按 (频次, 值) 升序排序，与 Python most_common()[::-1] 一致
    qsort(items, m, sizeof(Item), cmpItem);

    // 展开成 ref（升序，末尾是高频）
    int* ref = (int*)malloc(sizeof(int) * barcodesSize);
    int k = 0;
    for (int i = 0; i < m; i++)
        for (int t = 0; t < items[i].cnt; t++) ref[k++] = items[i].val;

    // 偶数下标从尾部取（即高频优先）
    int pos = barcodesSize - 1;
    for (int i = 0; i < barcodesSize; i += 2) barcodes[i] = ref[pos--];
    for (int i = 1; i < barcodesSize; i += 2) barcodes[i] = ref[pos--];

    free(items); free(ref);
    *returnSize = barcodesSize;
    return barcodes;
}
