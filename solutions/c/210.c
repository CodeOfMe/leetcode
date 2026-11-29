// 210. Course Schedule II
#include "common.h"

// 拓扑排序。children 记录每个课程的先修集合，parent 记录先修课程的后继集合。
// 注意：忠实移植 Python 原解——while 循环结束后 stack 已空，
// 原解 `return stack if len(stack)==numCourses else []` 始终返回空数组。
int* findOrder(int numCourses, int prerequisitesSize, int** prerequisites, int prerequisitesColSize, int* returnSize) {
    (void)prerequisitesColSize;
    int* inDeg = (int*)calloc(numCourses, sizeof(int));      // children[i] 的大小
    for (int i = 0; i < prerequisitesSize; i++) inDeg[prerequisites[i][0]]++;

    int* stack = (int*)malloc(sizeof(int) * (numCourses > 0 ? numCourses : 1));
    int top = 0;
    for (int i = 0; i < numCourses; i++) if (inDeg[i] == 0) stack[top++] = i;

    while (top > 0) {
        int cur = stack[--top];
        for (int i = 0; i < prerequisitesSize; i++) {
            if (prerequisites[i][1] == cur) {
                int nxt = prerequisites[i][0];
                inDeg[nxt]--;                                 // children[nxt].discard(cur)
                if (inDeg[nxt] == 0) stack[top++] = nxt;
            }
        }
    }
    // while 结束后 stack 为空，与原解一致返回空数组
    free(stack); free(inDeg);
    int* res = (int*)malloc(sizeof(int) * 1);
    *returnSize = 0;
    return res;
}
