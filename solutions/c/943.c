// 943. Find the Shortest Superstring
#include "common.h"

// 最大前缀重叠：b 的前缀落在 a 的后缀上
static int overlap943(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    for (int i = lb; i > 0; i--) {
        if (la >= i && strncmp(a + la - i, b, (size_t)i) == 0) return i;
    }
    return 0;
}

typedef struct {
    char** U;
    int n;
    int** ov;       // ov[i][j]：U[i] 与 U[j] 的最大重叠
    int* succMask;  // 达到最大重叠的后继位掩码
    char* res;      // 当前最短超级串
} Ctx943;

// sup 容量足够容纳 sup 加上后续拼接，调用方负责维护容量
static void dfs943(Ctx943* C, int i, char* sup, int usedLen, int st, int cap) {
    int n = C->n;
    // 上界剪枝：把剩余串直接拼接
    int tailLen = 0;
    for (int j = 0; j < n; j++) if (st & (1 << j)) tailLen += (int)strlen(C->U[j]);
    if (usedLen + tailLen < (int)strlen(C->res)) {
        strcpy(sup + usedLen, "");
        int p = usedLen;
        for (int j = 0; j < n; j++) if (st & (1 << j)) { strcpy(sup + p, C->U[j]); p += (int)strlen(C->U[j]); }
        strcpy(C->res, sup);
    }
    if (st == 0) return;

    int hasFollow = 0;
    for (int j = 0; j < n; j++)
        if ((st & (1 << j)) && (C->succMask[i] & (1 << j))) { hasFollow = 1; break; }

    if (hasFollow) {
        // 沿着最大重叠的后继继续延伸
        for (int j = 0; j < n; j++)
            if ((st & (1 << j)) && (C->succMask[i] & (1 << j))) {
                int save = usedLen;
                strcpy(sup + usedLen, C->U[j] + C->ov[i][j]);
                usedLen += (int)strlen(C->U[j] + C->ov[i][j]);
                dfs943(C, j, sup, usedLen, st & ~(1 << j), cap);
                sup[save] = '\0';
            }
    } else {
        // 开启一条新链：先放 nex，再接上它的最佳后继
        for (int nex = 0; nex < n; nex++) if (st & (1 << nex)) {
            for (int j = 0; j < n; j++)
                if ((st & (1 << j)) && j != nex && (C->succMask[nex] & (1 << j))) {
                    int save = usedLen;
                    strcpy(sup + usedLen, C->U[nex]);
                    usedLen += (int)strlen(C->U[nex]);
                    strcpy(sup + usedLen, C->U[j] + C->ov[nex][j]);
                    usedLen += (int)strlen(C->U[j] + C->ov[nex][j]);
                    dfs943(C, j, sup, usedLen, st & ~((1 << nex) | (1 << j)), cap);
                    sup[save] = '\0';
                }
        }
    }
}

char* shortestSuperstring(char** A, int ASize) {
    Ctx943 C;
    C.U = (char**)malloc(sizeof(char*) * (size_t)ASize);
    C.n = 0;
    // 去重，等价 set(A)
    for (int k = 0; k < ASize; k++) {
        int found = 0;
        for (int t = 0; t < C.n; t++) if (strcmp(C.U[t], A[k]) == 0) { found = 1; break; }
        if (!found) C.U[C.n++] = A[k];
    }
    int n = C.n;
    C.ov = (int**)malloc(sizeof(int*) * (size_t)n);
    C.succMask = (int*)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; i++) {
        C.ov[i] = (int*)calloc((size_t)n, sizeof(int));
        int best = -1;
        C.succMask[i] = 0;
        for (int j = 0; j < n; j++) if (i != j) {
            C.ov[i][j] = overlap943(C.U[i], C.U[j]);
            if (C.ov[i][j] > best) { best = C.ov[i][j]; C.succMask[i] = 1 << j; }
            else if (C.ov[i][j] == best) C.succMask[i] |= 1 << j;
        }
    }
    // 初始上界：全部拼接
    int total = 0;
    for (int k = 0; k < ASize; k++) total += (int)strlen(A[k]);
    C.res = (char*)malloc((size_t)total + 1);
    C.res[0] = '\0';
    for (int k = 0; k < ASize; k++) strcat(C.res, A[k]);

    int cap = total + 1;
    char* sup = (char*)malloc((size_t)cap);
    int full = (1 << n) - 1;
    for (int i = 0; i < n; i++) {
        int len = (int)strlen(C.U[i]);
        strcpy(sup, C.U[i]);
        dfs943(&C, i, sup, len, full & ~(1 << i), cap);
    }
    // 返回结果（按 LeetCode 约定不必 free）
    char* out = (char*)malloc((size_t)strlen(C.res) + 1);
    strcpy(out, C.res);
    free(C.U); free(C.succMask); free(C.res); free(sup);
    for (int i = 0; i < n; i++) free(C.ov[i]);
    free(C.ov);
    return out;
}
