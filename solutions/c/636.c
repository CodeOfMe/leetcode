// 636. Exclusive Time of Functions
#include "common.h"

// 解析每条日志 id:op:time，用栈维护正在运行的任务（记录开始时间与已累计的子任务时间）。
int* exclusiveTime(int n, char** logs, int logsSize, int* returnSize) {
    int* res = (int*)calloc(n, sizeof(int));
    *returnSize = n;
    int* stTime = (int*)malloc(sizeof(int) * logsSize);
    int* stPrev = (int*)malloc(sizeof(int) * logsSize);
    int top = 0; // 栈大小

    for (int i = 0; i < logsSize; i++) {
        int id, time; char op[16];
        sscanf(logs[i], "%d:%[^:]:%d", &id, op, &time);
        if (strcmp(op, "start") == 0) {
            stTime[top] = time; stPrev[top] = 0; top++;
        } else {
            top--;
            int duration = time - stTime[top] + 1;
            res[id] += duration - stPrev[top];
            if (top > 0) stPrev[top - 1] += duration;
        }
    }
    free(stTime); free(stPrev);
    return res;
}
