// 749. Contain Virus
#include "common.h"

// 忠实还原 Python：反复找出边界最大的感染区域并隔离（计墙数），然后让其余感染区扩散，
// 直到没有新感染。grid 值：1=活跃感染，0=未感染，2=已隔离。
static int N, M;
static int** G;
static const int DR[4] = {-1, 1, 0, 0};
static const int DC[4] = {0, 0, -1, 1};

typedef struct { int* cells; int n; } Region;

static inline bool inbounds(int r, int c) { return r >= 0 && r < N && c >= 0 && c < M; }

// 找出所有由值 1 构成的连通区域（BFS）
static int findRegions(Region* out) {
    bool* seen = (bool*)calloc(N * M, sizeof(bool));
    int cnt = 0;
    for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) {
        if (G[r][c] == 1 && !seen[r * M + c]) {
            int* cells = (int*)malloc(sizeof(int) * (N * M));
            int n = 0;
            int* front = (int*)malloc(sizeof(int) * (N * M));
            int fn = 0;
            front[fn++] = r * M + c;
            seen[r * M + c] = true;
            while (fn > 0) {
                int cur = front[--fn];
                cells[n++] = cur;
                int cr = cur / M, cc = cur % M;
                for (int d = 0; d < 4; d++) {
                    int rr = cr + DR[d], cc2 = cc + DC[d];
                    if (inbounds(rr, cc2) && G[rr][cc2] == 1 && !seen[rr * M + cc2]) {
                        seen[rr * M + cc2] = true;
                        front[fn++] = rr * M + cc2;
                    }
                }
            }
            free(front);
            out[cnt].cells = cells; out[cnt].n = n; cnt++;
        }
    }
    free(seen);
    return cnt;
}

// 计算区域的边界（值为 0 的相邻格），写入 boundmask，返回边界格数
static int boundarySize(Region* reg, bool* boundmask) {
    int bcnt = 0;
    for (int i = 0; i < reg->n; i++) {
        int cur = reg->cells[i]; int r = cur / M, c = cur % M;
        for (int d = 0; d < 4; d++) {
            int rr = r + DR[d], cc = c + DC[d];
            if (inbounds(rr, cc) && G[rr][cc] == 0 && !boundmask[rr * M + cc]) {
                boundmask[rr * M + cc] = true; bcnt++;
            }
        }
    }
    return bcnt;
}

// 隔离区域所需墙数：对每个边界格，统计其属于该区域的相邻感染格
static int regWalls(bool* regmask, bool* boundmask) {
    int walls = 0;
    for (int idx = 0; idx < N * M; idx++) if (boundmask[idx]) {
        int r = idx / M, c = idx % M;
        for (int d = 0; d < 4; d++) {
            int rr = r + DR[d], cc = c + DC[d];
            if (inbounds(rr, cc) && G[rr][cc] == 1 && regmask[rr * M + cc]) walls++;
        }
    }
    return walls;
}

int containVirus(int** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0) return 0;
    N = gridSize; M = gridColSize[0]; G = grid;
    int gwalls = 0;
    Region* regs = (Region*)malloc(sizeof(Region) * (N * M));
    while (1) {
        int rc = findRegions(regs);
        if (rc == 0) break;
        // 找出边界最大的区域（并列时取先出现者，与 Python max 一致）
        bool** bounds = (bool**)malloc(sizeof(bool*) * rc);
        int best = -1, bestb = -1;
        for (int i = 0; i < rc; i++) {
            bounds[i] = (bool*)calloc(N * M, sizeof(bool));
            int bsz = boundarySize(&regs[i], bounds[i]);
            if (bsz > bestb) { bestb = bsz; best = i; }
        }
        // 选定区域的墙数
        bool* regmask = (bool*)calloc(N * M, sizeof(bool));
        for (int i = 0; i < regs[best].n; i++) regmask[regs[best].cells[i]] = true;
        gwalls += regWalls(regmask, bounds[best]);
        free(regmask);
        // 将选定区域标记为已隔离（2）
        for (int i = 0; i < regs[best].n; i++) { int cur = regs[best].cells[i]; G[cur / M][cur % M] = 2; }
        for (int i = 0; i < rc; i++) { free(regs[i].cells); free(bounds[i]); }
        // 计算新的感染扩散
        bool* infected = (bool*)calloc(N * M, sizeof(bool));
        bool any = false;
        for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) if (G[r][c] == 1) {
            for (int d = 0; d < 4; d++) {
                int rr = r + DR[d], cc = c + DC[d];
                if (inbounds(rr, cc) && G[rr][cc] == 0 && !infected[rr * M + cc]) {
                    infected[rr * M + cc] = true; any = true;
                }
            }
        }
        for (int idx = 0; idx < N * M; idx++) if (infected[idx]) G[idx / M][idx % M] = 1;
        free(infected);
        if (!any) break;
    }
    free(regs);
    return gwalls;
}
