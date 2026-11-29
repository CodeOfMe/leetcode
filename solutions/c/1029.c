// 1029. Two City Scheduling
#include "common.h"

// 按 |A-B| 升序排序（qsort 不稳定，用原始下标做 tie-break 复现 Python 的稳定排序），
// 再从差值最大的人开始贪心分配：去 A 更便宜且 A 未满，或 B 已满，则去 A。
typedef struct { int c1, c2, idx; } Person;

static int cmp_person(const void* a, const void* b) {
    const Person* p = (const Person*)a;
    const Person* q = (const Person*)b;
    int d = abs(p->c1 - p->c2) - abs(q->c1 - q->c2);
    if (d != 0) return d;
    return p->idx - q->idx;   // 同差值保持原顺序，等价于 Python 稳定排序
}

int twoCitySchedCost(int** costs, int costsSize, int* costsColSize) {
    (void)costsColSize;
    int n = costsSize;
    Person* ps = (Person*)malloc(sizeof(Person) * (n > 0 ? n : 1));
    for (int i = 0; i < n; i++) {
        ps[i].c1 = costs[i][0];
        ps[i].c2 = costs[i][1];
        ps[i].idx = i;
    }
    qsort(ps, n, sizeof(Person), cmp_person);

    int a = 0, b = 0, N = n / 2, total = 0;
    for (int i = n - 1; i >= 0; i--) {          // 反向遍历：优先处理差值大的
        int c1 = ps[i].c1, c2 = ps[i].c2;
        if ((c1 <= c2 && a < N) || b >= N) {
            total += c1; a += 1;
        } else {
            total += c2; b += 1;
        }
    }
    free(ps);
    return total;
}
