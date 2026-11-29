// 488. Zuma Game
#include "common.h"

// DFS：s 当前字符串状态，c 手头字符计数（按字母索引）。返回最少步数，无法完成返回 -1
static int g_c[128]; // Counter(hand)

static int dfs(const char* s, int len) {
    if (len == 0) return 0;
    int res = INT_MAX;
    int i = 0;
    while (i < len) {
        int j = i + 1;
        while (j < len && s[i] == s[j]) j += 1;
        int incr = 3 - (j - i);
        unsigned char ch = (unsigned char)s[i];
        if (g_c[ch] >= incr) {
            if (incr < 0) incr = 0;
            g_c[ch] -= incr;
            // s[:i] + s[j:]
            char* ns = (char*)malloc(sizeof(char) * (len + 1));
            int nl = 0;
            for (int t = 0; t < i; t++) ns[nl++] = s[t];
            for (int t = j; t < len; t++) ns[nl++] = s[t];
            int tep = dfs(ns, nl);
            free(ns);
            if (tep >= 0 && tep + incr < res) res = tep + incr;
            g_c[ch] += incr;
        }
        i = j;
    }
    return (res != INT_MAX) ? res : -1;
}

int findMinStep(char* board, char* hand) {
    for (int i = 0; i < 128; i++) g_c[i] = 0;
    for (const char* p = hand; *p; p++) g_c[(unsigned char)*p] += 1;
    return dfs(board, (int)strlen(board));
}
