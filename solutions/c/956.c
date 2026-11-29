// 956. Tallest Billboard
#include "common.h"

// 开放寻址哈希表：差值 d -> 该差值下某一侧的较大高度 h
#define TAB (1 << 15)
static int tk[TAB], tv[TAB];
static char tu[TAB];
static unsigned thash(int k) { return (unsigned)k * 2654435761u & (TAB - 1); }
static int tget(int k, int def) { // 不存在返回 def
    unsigned i = thash(k);
    while (tu[i]) { if (tk[i] == k) return tv[i]; i = (i + 1) & (TAB - 1); }
    return def;
}
static void tput(int k, int v) {
    unsigned i = thash(k);
    while (tu[i]) { if (tk[i] == k) { if (v > tv[i]) tv[i] = v; return; } i = (i + 1) & (TAB - 1); }
    tu[i] = 1; tk[i] = k; tv[i] = v;
}

int tallestBillboard(int* rods, int rodsSize) {
    for (int i = 0; i < TAB; i++) tu[i] = 0;
    tput(0, 0); // dp = {0: 0}
    // 用快照数组遍历，避免迭代中修改原表
    int keys[4096], vals[4096], n = 0;
    for (int t = 0; t < rodsSize; t++) {
        int x = rods[t];
        n = 0;
        for (unsigned i = 0; i < TAB; i++) if (tu[i]) { keys[n] = tk[i]; vals[n] = tv[i]; n++; }
        for (int j = 0; j < n; j++) {
            int d = keys[j], h = vals[j];
            // 同侧叠加：差值增大为 d+x
            int nd1 = d + x;
            int cur1 = tget(nd1, -1);
            if (h > cur1) tput(nd1, h);
            // 短的一侧 + x：差值变 abs(d-x)，较长侧高度增加 min(d,x)
            int nd2 = d - x; if (nd2 < 0) nd2 = -nd2;
            int nv = h + (d < x ? d : x);
            int cur2 = tget(nd2, -1);
            if (nv > cur2) tput(nd2, nv);
        }
    }
    return tget(0, 0);
}
