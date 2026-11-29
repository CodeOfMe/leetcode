// 207. Course Schedule
#include "common.h"

// 用三色 DFS 检测有向图是否存在环：-1 未访问，0 正在访问，1 已完全访问。
static bool cycle(int course, int** route, int* routeLen, int* visited) {
    visited[course] = 0;  // 标记正在访问该节点
    for (int i = 0; i < routeLen[course]; i++) {
        int nxt = route[course][i];
        if (visited[nxt] == 0 || (visited[nxt] == -1 && cycle(nxt, route, routeLen, visited)))
            return true;
    }
    visited[course] = 1;  // 标记已完全访问该节点
    return false;
}

bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize) {
    (void)prerequisitesColSize;
    // 构建邻接表与初始化访问状态数组
    int* deg = (int*)calloc(numCourses, sizeof(int));
    for (int i = 0; i < prerequisitesSize; i++) deg[prerequisites[i][1]]++;
    int** route = (int**)malloc(sizeof(int*) * numCourses);
    int* routeLen = (int*)calloc(numCourses, sizeof(int));
    for (int i = 0; i < numCourses; i++) route[i] = (int*)malloc(sizeof(int) * (deg[i] > 0 ? deg[i] : 1));
    for (int i = 0; i < prerequisitesSize; i++) {
        int a = prerequisites[i][0], b = prerequisites[i][1];
        route[b][routeLen[b]++] = a;
    }
    int* visited = (int*)malloc(sizeof(int) * numCourses);
    for (int i = 0; i < numCourses; i++) visited[i] = -1;

    bool ok = true;
    for (int i = 0; i < numCourses; i++) {
        if (visited[i] == -1 && cycle(i, route, routeLen, visited)) { ok = false; break; }
    }
    for (int i = 0; i < numCourses; i++) free(route[i]);
    free(route); free(routeLen); free(deg); free(visited);
    return ok;
}
