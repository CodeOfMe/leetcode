// 447. Number of Boomerangs
#include "common.h"

static int cmp_ll(const void* a, const void* b) {
    long long x = *(const long long*)a, y = *(const long long*)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

// 对每个点统计到其它点的距离出现次数（用排序分组代替哈希），相同距离 c 个贡献 c*(c-1)
int numberOfBoomerangs(int** points, int pointsSize, int* pointsColSize) {
    (void)pointsColSize;
    int n = pointsSize, res = 0;
    long long* d = (long long*)malloc(sizeof(long long) * (n > 0 ? n : 1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long dx = (long long)points[i][0] - points[j][0];
            long long dy = (long long)points[i][1] - points[j][1];
            d[j] = dx * dx + dy * dy;
        }
        qsort(d, n, sizeof(long long), cmp_ll);
        int cnt = 1;
        for (int k = 1; k <= n; k++) {
            if (k < n && d[k] == d[k - 1]) cnt++;
            else { res += cnt * (cnt - 1); cnt = 1; }
        }
    }
    free(d);
    return res;
}
