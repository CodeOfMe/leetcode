// 149. Max Points on a Line
#include "common.h"

// common.h 未定义 Point，此题需自行定义
struct Point { int x; int y; };

// 计算两点之间的斜率，或者判断为垂直线
int maxPoints(struct Point* points, int pointsSize) {
    int mcap = pointsSize + 1;
    double* key = malloc(sizeof(double) * mcap);   // 斜率键，垂直线用 INFINITY 表示
    int* cnt = malloc(sizeof(int) * mcap);
    int mlen, res = 0;

    for (int i = 0; i < pointsSize; i++) {
        struct Point* p1 = &points[i];
        // 若该点(i)被前面的点作为共线点处理过则跳过，避免重复计算
        int seen = 0;
        for (int k = 0; k < i; k++) {
            if (points[k].x == p1->x && points[k].y == p1->y) { seen = 1; break; }
        }
        if (!seen) {
            mlen = 0;          // 清空斜率集合，重新计算
            int dup = 0, path = 0; // 重复点数与经过当前点的直线最大额外出点数

            for (int j = 0; j < pointsSize; j++) {
                if (i != j) { // 确保不与自身比较
                    struct Point* p2 = &points[j];
                    double cur;
                    if (p1->x == p2->x) {
                        if (p1->y == p2->y) { // 两点完全相同，视为重复点
                            dup++;
                            continue;
                        } else {
                            cur = INFINITY;   // 垂直线标记
                        }
                    } else {
                        // 对应 Python 里 *100 再除的写法
                        cur = ((double)(p1->y - p2->y) * 100.0) / (double)(p1->x - p2->x);
                    }
                    int f = -1;
                    for (int k = 0; k < mlen; k++) {
                        if (key[k] == cur) { f = k; break; }
                    }
                    if (f < 0) { key[mlen] = cur; cnt[mlen] = 1; f = mlen++; }
                    else cnt[f]++;
                    if (cnt[f] > path) path = cnt[f];
                }
            }
            // 计算当前点下的最大点数，并更新全局结果
            if (path + dup + 1 > res) res = path + dup + 1;
        }
    }
    free(key);
    free(cnt);
    return res;
}
