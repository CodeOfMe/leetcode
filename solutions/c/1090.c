// 1090. Largest Values From Labels
#include "common.h"

// 用最大堆按 value 贪心选取，忠实还原 Python 的堆解法。
// 堆元素编码为 (value, label)，按 value 降序弹出。
typedef struct { int val; int lab; } Node1090;

static void heap_push1090(Node1090* h, int* sz, Node1090 e) {
    int i = (*sz)++;
    h[i] = e;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p].val >= h[i].val) break; // 父节点更大则停止（最大堆）
        Node1090 t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}
static Node1090 heap_pop1090(Node1090* h, int* sz) {
    Node1090 top = h[0];
    h[0] = h[--(*sz)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *sz && h[l].val > h[m].val) m = l;
        if (r < *sz && h[r].val > h[m].val) m = r;
        if (m == i) break;
        Node1090 t = h[m]; h[m] = h[i]; h[i] = t;
        i = m;
    }
    return top;
}

int largestValsFromLabels(int* values, int valuesSize, int* labels, int labelsSize,
                          int num_wanted, int use_limit) {
    // 记录每个标签的使用次数（按最大标签值动态分配，兼容任意标签范围）
    int maxLab = 0;
    for (int i = 0; i < labelsSize; i++) if (labels[i] > maxLab) maxLab = labels[i];
    int* cnt = (int*)calloc(maxLab + 1, sizeof(int));

    // 构建最大堆（按 value）
    Node1090* heap = (Node1090*)malloc(sizeof(Node1090) * valuesSize);
    int hsz = 0;
    for (int i = 0; i < valuesSize; i++) {
        Node1090 e; e.val = values[i]; e.lab = labels[i];
        heap_push1090(heap, &hsz, e);
    }

    int use = 0, sm = 0; // 使用次数和总和
    // 当剩余想要的数量大于零且堆中还有元素时
    while (use < num_wanted && hsz > 0) {
        Node1090 e = heap_pop1090(heap, &hsz); // 弹出当前最大的值及其标签
        int b = e.lab;
        if (cnt[b] < use_limit) { // 检查该标签是否已达到限制
            sm += e.val;          // 更新总和
            use += 1;             // 增加使用次数
            cnt[b] += 1;          // 标记此标签已被使用一次
        }
    }
    free(heap);
    free(cnt);
    return sm;
}
