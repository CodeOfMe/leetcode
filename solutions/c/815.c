// 815. Bus Routes
#include "common.h"

// BFS 按“乘车次数”分层：travel 是当前层可达的站点集合，
// 每扩展一层 travelTaken 加一；站点 -> 线路 用 path 邻接表表示。
int numBusesToDestination(int** routes, int routesSize, int* routesColSize, int source, int target) {
    if (source == target) return 0;

    // 收集所有出现的站点，建立站点 -> 线路 的映射（用排序数组 + 二分做集合）
    // 这里用简单的开放寻址哈希：站点值 -> 线路索引列表
    // 站点值范围 0..10000，线路数 <= 500，直接用 vector 风格数组
    int maxStop = 0;
    for (int i = 0; i < routesSize; i++)
        for (int j = 0; j < routesColSize[i]; j++)
            if (routes[i][j] > maxStop) maxStop = routes[i][j];

    // path[stop] 存经过该站点的线路索引列表
    int **path = (int**)malloc(sizeof(int*) * (maxStop + 1));
    int *pathLen = (int*)calloc(maxStop + 1, sizeof(int));
    int *pathCap = (int*)calloc(maxStop + 1, sizeof(int));
    for (int i = 0; i <= maxStop; i++) path[i] = NULL;
    for (int i = 0; i < routesSize; i++) {
        for (int j = 0; j < routesColSize[i]; j++) {
            int bus = routes[i][j];
            if (pathLen[bus] == pathCap[bus]) {
                pathCap[bus] = pathCap[bus] ? pathCap[bus] * 2 : 4;
                path[bus] = (int*)realloc(path[bus], sizeof(int) * pathCap[bus]);
            }
            path[bus][pathLen[bus]++] = i;
        }
    }

    char *used = (char*)calloc(routesSize, 1);
    int *travel = (int*)malloc(sizeof(int) * (maxStop + 1));
    int travelSize = 0;
    travel[travelSize++] = source;
    int travelTaken = 0;

    while (travelSize > 0) {
        int *newTravel = (int*)malloc(sizeof(int) * (maxStop + 1));
        int newSize = 0;
        for (int t = 0; t < travelSize; t++) {
            int bus = travel[t];
            if (bus == target) { free(newTravel); free(travel); goto done; }
            for (int r = 0; r < pathLen[bus]; r++) {
                int route = path[bus][r];
                if (!used[route]) {
                    used[route] = 1;
                    for (int s = 0; s < routesColSize[route]; s++) {
                        int nextBus = routes[route][s];
                        if (nextBus != bus) newTravel[newSize++] = nextBus;
                    }
                }
            }
        }
        free(travel);
        travel = newTravel;
        travelSize = newSize;
        travelTaken += 1;
    }
    travelTaken = -1;

done:
    for (int i = 0; i <= maxStop; i++) free(path[i]);
    free(path); free(pathLen); free(pathCap);
    free(used); free(travel);
    return travelTaken;
}
