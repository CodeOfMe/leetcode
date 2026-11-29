// 874. Walking Robot Simulation
#include "common.h"

// 障碍物用哈希集合查找；方向 下/左/上/右，d 为当前方向索引
typedef struct { long long x, y; } P874;

static int cmpP(const void* a, const void* b) {
    const P874* pa = (const P874*)a;
    const P874* pb = (const P874*)b;
    if (pa->x != pb->x) return pa->x < pb->x ? -1 : 1;
    if (pa->y != pb->y) return pa->y < pb->y ? -1 : 1;
    return 0;
}

// 二分查找点 (x,y) 是否在已排序的 obstacles 数组中
static int hasObs(P874* obs, int n, long long x, long long y) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (obs[mid].x == x && obs[mid].y == y) return 1;
        if (obs[mid].x < x || (obs[mid].x == x && obs[mid].y <= y)) lo = mid + 1;
        else hi = mid - 1;
    }
    return 0;
}

int robotSim(int* commands, int commandsSize, int** obstacles, int obstaclesSize, int* obstaclesColSize) {
    static const int move[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
    int i = 0, j = 0, d = 3, mx = 0;
    // 排序障碍物以便二分查找
    P874* obs = (P874*)malloc(sizeof(P874) * obstaclesSize);
    for (int k = 0; k < obstaclesSize; k++) {
        obs[k].x = obstacles[k][0];
        obs[k].y = obstacles[k][1];
    }
    qsort(obs, obstaclesSize, sizeof(P874), cmpP);

    for (int c = 0; c < commandsSize; c++) {
        int command = commands[c];
        if (command == -2) {       // 右转
            d = (d + 1) % 4;
        } else if (command == -1) { // 左转
            d = (d - 1 + 4) % 4;
        } else {
            int x = move[d][0], y = move[d][1];
            while (command && !hasObs(obs, obstaclesSize, i + x, j + y)) {
                i += x;
                j += y;
                command--;
            }
        }
        int dist2 = i * i + j * j;
        if (dist2 > mx) mx = dist2;
    }
    free(obs);
    return mx;
}
