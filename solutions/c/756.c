// 756. Pyramid Transition Matrix
#include "common.h"

// 忠实还原 Python 的 DFS：r 是当前行，q 是正在构建的下一行，i 是当前索引。
// 对每个候选字符 c：若 r[i:i+2]+c 在 allowed 中，则
//   (i==len(r)-2 且 dfs(q+c,"",0)) 或 dfs(r,q+c,i+1) 成立即返回 True。
static const char* CHARS = "ABCDEFG";
static char** g_allowed;
static int g_n;

static bool inAllowed(const char* s) {
    for (int i = 0; i < g_n; i++) if (strcmp(g_allowed[i], s) == 0) return true;
    return false;
}

static bool dfs(const char* r, const char* q, int i) {
    int lenr = (int)strlen(r);
    if (lenr == 1) return true; // 当前行长度为 1，金字塔构建成功
    for (int ci = 0; ci < 7; ci++) {
        char c = CHARS[ci];
        // 组合 r[i:i+2] + c（r[i:i+2] 越界时取剩余字符）
        char buf[16]; int k = 0;
        for (int j = i; j < i + 2 && j < lenr; j++) buf[k++] = r[j];
        buf[k++] = c; buf[k] = '\0';
        if (inAllowed(buf)) {
            // q + c
            char qc[64]; int ql = (int)strlen(q);
            memcpy(qc, q, ql); qc[ql] = c; qc[ql + 1] = '\0';
            bool branch = false;
            if (i == lenr - 2) {                 // 最后一对：尝试用下一行 q+c 递归
                if (dfs(qc, "", 0)) branch = true;
            }
            if (!branch && dfs(r, qc, i + 1)) branch = true; // 否则推进 i
            if (branch) return true;
        }
    }
    return false;
}

bool pyramidTransition(char* bottom, char** allowed, int allowedSize) {
    g_allowed = allowed; g_n = allowedSize;
    return dfs(bottom, "", 0);
}
