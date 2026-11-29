// 39. Combination Sum
#include "common.h"

// 迭代栈：每个状态记录 (当前和, 当前组合, 起始下标)，忠实还原 Python 的栈解法
typedef struct {
    int sum;
    int right;
    int* path;
    int len;
} State;

int** combinationSum(int* candidates, int candidatesSize, int target,
                     int* returnSize, int** returnColumnSizes) {
    int n = candidatesSize;

    // 结果存储：动态增长
    int cap = 64, sz = 0;
    int** res = (int**)malloc(sizeof(int*) * cap);
    int* colSizes = (int*)malloc(sizeof(int) * cap);

    // 栈存储
    int scap = 64, sn = 0;
    State* stack = (State*)malloc(sizeof(State) * scap);

    // 初始状态 (0, [], 0)
    stack[sn].sum = 0; stack[sn].right = 0; stack[sn].path = NULL; stack[sn].len = 0; sn++;

    while (sn > 0) {
        sn--;
        State cur = stack[sn];

        for (int i = cur.right; i < n; i++) {
            int ns = cur.sum + candidates[i];
            if (ns < target) {
                // 压入新状态，复制路径
                if (sn == scap) { scap *= 2; stack = (State*)realloc(stack, sizeof(State) * scap); }
                int* np = (int*)malloc(sizeof(int) * (cur.len + 1));
                for (int k = 0; k < cur.len; k++) np[k] = cur.path[k];
                np[cur.len] = candidates[i];
                stack[sn].sum = ns; stack[sn].right = i; stack[sn].path = np; stack[sn].len = cur.len + 1;
                sn++;
            } else if (ns == target) {
                // 找到一组解
                if (sz == cap) { cap *= 2; res = (int**)realloc(res, sizeof(int*) * cap); colSizes = (int*)realloc(colSizes, sizeof(int) * cap); }
                int* rp = (int*)malloc(sizeof(int) * (cur.len + 1));
                for (int k = 0; k < cur.len; k++) rp[k] = cur.path[k];
                rp[cur.len] = candidates[i];
                res[sz] = rp; colSizes[sz] = cur.len + 1; sz++;
            }
        }

        free(cur.path);
    }

    free(stack);
    *returnSize = sz;
    *returnColumnSizes = colSizes;
    return res;
}
