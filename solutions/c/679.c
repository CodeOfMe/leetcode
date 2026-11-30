// 679. 24 Game
#include "common.h"
#include <math.h>

// 忠实还原 Python 的 BFS 思路：每个状态是一个数组 a，
// a[0]=group1（NAN 表示 Python 里的 None），a[1]=group2，a[2..]=rest（剩余原始数字）。
// 每轮把 group2 与某个 rest[i] 做四则运算，或把 group1、group2 合并，rest 缩短一位。
typedef struct { double *a; int total; } State;

static void push(State **arr, int *n, int *cap, State s) {
    if (*n == *cap) { *cap = *cap ? *cap * 2 : 16; *arr = realloc(*arr, sizeof(State) * (*cap)); }
    (*arr)[(*n)++] = s;
}

bool judgePoint24(int* nums, int numsSize) {
    int n = numsSize;
    State *q = NULL; int qn = 0, qc = 0;
    // 初始状态：group1=None，group2=nums[i]，rest 为其余数字
    for (int i = 0; i < n; i++) {
        double *a = (double*)malloc(sizeof(double) * (n + 1));
        a[0] = NAN;
        a[1] = (double)nums[i];
        int k = 2;
        for (int j = 0; j < n; j++) if (j != i) a[k++] = (double)nums[j];
        push(&q, &qn, &qc, (State){a, n + 1});
    }

    while (qn > 0) {
        State *newq = NULL; int nn = 0, nc = 0;
        for (int s = 0; s < qn; s++) {
            double *a = q[s].a; int total = q[s].total;
            int r = total - 2;            // rest 长度
            double g1 = a[0], g2 = a[1];
            int has1 = !isnan(g1);        // group1 is not None

            if (r == 0) {
                // not rest and group1（truthy）：对 group1、group2 做四则运算
                if (has1 && g1 != 0.0) {
                    double cands[4] = {g1 + g2, g1 - g2, g1 * g2, (g2 != 0.0) ? g1 / g2 : 0.0};
                    for (int t = 0; t < 4; t++) {
                        double res = cands[t];
                        if (res >= 23.999 && res <= 24.0001) return true;
                    }
                }
                // not rest and not group1：直接看 group2
                if ((!has1 || g1 == 0.0) && g2 >= 23.999 && g2 <= 24.0001) return true;
            }

            for (int i = 0; i < r; i++) {
                double ri = a[2 + i];
                // group2 与 rest[i] 的四则运算，结果放进 group2
                double ng2[5] = {g2 + ri, g2 - ri, ri - g2, g2 * ri, g2 / ri};
                for (int t = 0; t < 5; t++) {
                    double *b = (double*)malloc(sizeof(double) * (total - 1));
                    b[0] = g1; b[1] = ng2[t];
                    int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                    push(&newq, &nn, &nc, (State){b, total - 1});
                }
                // group2 truthy 时，rest[i] / group2 也放进 group2
                if (g2 != 0.0) {
                    double *b = (double*)malloc(sizeof(double) * (total - 1));
                    b[0] = g1; b[1] = ri / g2;
                    int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                    push(&newq, &nn, &nc, (State){b, total - 1});
                }
                if (has1) {
                    // group1 is not None：把 group1、group2 合并成新的 group1，rest[i] 成为 group2
                    double ng1[3] = {g1 + g2, g1 - g2, g1 * g2};
                    for (int t = 0; t < 3; t++) {
                        double *b = (double*)malloc(sizeof(double) * (total - 1));
                        b[0] = ng1[t]; b[1] = ri;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        push(&newq, &nn, &nc, (State){b, total - 1});
                    }
                    if (g2 != 0.0) {
                        double *b = (double*)malloc(sizeof(double) * (total - 1));
                        b[0] = g1 / g2; b[1] = ri;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        push(&newq, &nn, &nc, (State){b, total - 1});
                    }
                } else {
                    // group1 is None：group2 成为新的 group1，rest[i] 成为 group2
                    double *b = (double*)malloc(sizeof(double) * (total - 1));
                    b[0] = g2; b[1] = ri;
                    int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                    push(&newq, &nn, &nc, (State){b, total - 1});
                }
            }
        }
        for (int s = 0; s < qn; s++) free(q[s].a);
        free(q);
        q = newq; qn = nn;
    }
    return false;
}
