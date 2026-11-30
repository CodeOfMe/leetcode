// 455. Assign Cookies
#include "common.h"

// 贪心：升序排序后，最小需求配最小可满足的饼干（等价于 Python 降序后从尾部 pop）
static int cmp_asc(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int findContentChildren(int* g, int gSize, int* s, int sSize) {
    qsort(g, gSize, sizeof(int), cmp_asc);
    qsort(s, sSize, sizeof(int), cmp_asc);
    int i = 0, j = 0, res = 0;
    while (i < gSize && j < sSize) {
        if (g[i] <= s[j]) { res++; i++; j++; }
        else { j++; }
    }
    return res;
}
