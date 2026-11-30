// 939. Minimum Area Rectangle
#include "common.h"

// 按 (x,y) 排序比较器
static int cmpPoint(const void* a, const void* b) {
    int* pa = *(int**)a;
    int* pb = *(int**)b;
    if (pa[0] != pb[0]) return pa[0] - pb[0];
    return pa[1] - pb[1];
}

int minAreaRect(int** points, int pointsSize, int* pointsColSize) {
    (void)pointsColSize;
    // 用开放寻址哈希表还原 Python 里 seen = defaultdict(dict) 的嵌套结构，
    // 键 = base*100001 + y，值 = 上一次出现该 y 的横坐标 x
    long long HT = 1;
    while (HT < (long long)pointsSize * pointsSize + 4) HT <<= 1;
    long long* keys = (long long*)malloc(sizeof(long long) * (size_t)HT);
    long long* vals = (long long*)malloc(sizeof(long long) * (size_t)HT);
    for (long long i = 0; i < HT; i++) { keys[i] = -1; vals[i] = 0; }

    // 先按 x,y 排序，便于后续处理
    qsort(points, (size_t)pointsSize, sizeof(int*), cmpPoint);

    int baseX = -1;
    int* bases = (int*)malloc(sizeof(int) * (size_t)pointsSize);  // 当前横坐标下的基线 y 值
    int baseCnt = 0;
    long long res = -1;  // -1 表示尚未找到矩形（等价于 Python 的 inf）

    for (int p = 0; p < pointsSize; p++) {
        int x = points[p][0], y = points[p][1];
        if (x != baseX) {           // 进入新的横坐标，清空 bases
            baseX = x;
            baseCnt = 0;
        }
        for (int bi = 0; bi < baseCnt; bi++) {
            int base = bases[bi];
            long long key = (long long)base * 100001 + y;
            long long h = key % HT;
            while (keys[h] != -1 && keys[h] != key) h = (h + 1) % HT;
            if (keys[h] == key) {   // 存在 y 值相同的点，计算矩形面积
                long long area = (long long)(x - (int)vals[h]) * (y - base);
                if (res < 0 || area < res) res = area;
            } else {
                keys[h] = key;
            }
            vals[h] = x;            // 记录当前 x 坐标下的基线 y 值
        }
        bases[baseCnt++] = y;       // 将当前 y 加入 bases，供后续比较
    }
    free(keys); free(vals); free(bases);
    return res < 0 ? 0 : (int)res;
}
