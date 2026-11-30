// 216. Combination Sum III
#include "common.h"

// Python 用队列(stack.pop(0) 即 FIFO 广度优先)：状态 (sm, path, index, k_val)。
// 这里用同样的 FIFO 顺序，状态里存 path 的拷贝。
typedef struct { int sm; int k; int index; int* path; int plen; } St;

int** combinationSum3(int k, int n, int* returnSize, int** returnColumnSizes) {
    int** res = NULL; int rc = 0;
    int* rcol = NULL;
    // 队列（双向链表式动态数组），初始放入 (0, [], 0, k)
    St* q = (St*)malloc(sizeof(St));
    int head = 0, tail = 1;
    q[0].sm = 0; q[0].k = k; q[0].index = 0; q[0].path = NULL; q[0].plen = 0;
    int cap = 1;
    int nums[9]; for (int i = 0; i < 9; i++) nums[i] = i + 1; // range(1,10)

    while (head < tail) {
        St cur = q[head++];
        for (int i = cur.index; i < 9; i++) {
            if (cur.sm + nums[i] < n && cur.k > 0) {
                if (tail == cap) { cap *= 2; q = (St*)realloc(q, sizeof(St) * cap); }
                int* np = (int*)malloc(sizeof(int) * (cur.plen + 1));
                for (int j = 0; j < cur.plen; j++) np[j] = cur.path[j];
                np[cur.plen] = nums[i];
                q[tail].sm = cur.sm + nums[i]; q[tail].k = cur.k - 1;
                q[tail].index = i + 1; q[tail].path = np; q[tail].plen = cur.plen + 1;
                tail++;
            } else if (cur.sm + nums[i] == n && cur.k == 1) {
                int* row = (int*)malloc(sizeof(int) * (cur.plen + 1));
                for (int j = 0; j < cur.plen; j++) row[j] = cur.path[j];
                row[cur.plen] = nums[i];
                res = (int**)realloc(res, sizeof(int*) * (rc + 1));
                rcol = (int*)realloc(rcol, sizeof(int) * (rc + 1));
                res[rc] = row; rcol[rc] = cur.plen + 1; rc++;
            }
        }
        free(cur.path);
    }
    free(q);
    *returnSize = rc;
    *returnColumnSizes = rcol;
    return res;
}
