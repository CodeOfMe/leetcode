// 957. Prison Cells After N Days
#include "common.h"

int* prisonAfterNDays(int* cells, int cellsSize, int N, int* returnSize) {
    int n = cellsSize;
    int cur = 0;                       // 用位掩码表示当天状态（替代 Python 的字符串）
    for (int i = 0; i < n; i++) if (cells[i]) cur |= (1 << i);

    int states = 1 << n;               // 状态总数（本题 n=8）
    int* day_of = (int*)malloc(sizeof(int) * states);
    for (int i = 0; i < states; i++) day_of[i] = -1;
    int* day_state = (int*)malloc(sizeof(int) * (states + 2));

    int day = 0;
    while (day_of[cur] == -1) {        // 记录状态与对应天数，直到出现重复
        day_of[cur] = day;
        day_state[day] = cur;
        if (day == N) {
            int* res = (int*)malloc(sizeof(int) * n);
            for (int i = 0; i < n; i++) res[i] = (cur >> i) & 1;
            *returnSize = n;
            free(day_of); free(day_state);
            return res;
        }
        day++;
        int nxt = 0;                   // 两端恒为 0，内部看两侧是否相同
        for (int i = 1; i < n - 1; i++) {
            int a = (cur >> (i - 1)) & 1, b = (cur >> (i + 1)) & 1;
            if (a == b) nxt |= (1 << i);
        }
        cur = nxt;
    }
    // 利用循环节直接跳到第 N 天
    int start = day_of[cur];
    int period = day - start;
    int target = start + (N - start) % period;
    int res_state = day_state[target];
    int* res = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) res[i] = (res_state >> i) & 1;
    *returnSize = n;
    free(day_of); free(day_state);
    return res;
}
