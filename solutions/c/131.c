// 131. Palindrome Partitioning
#include "common.h"

// 判断字符串是否回文
static bool isPal(const char* s) {
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) { if (s[l] != s[r]) return false; l++; r++; }
    return true;
}

// 拼接两个字符串
static char* concatStr(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    char* r = (char*)malloc(la + lb + 1);
    memcpy(r, a, la); memcpy(r + la, b, lb); r[la + lb] = 0;
    return r;
}

// 一个分割方案：若干子串
typedef struct { char** parts; int cnt; } Part;

// 复制 src[0..keepCnt-1] 再追加 add
static Part makePart(char** src, int keepCnt, const char* add) {
    Part p; p.cnt = keepCnt + 1;
    p.parts = (char**)malloc(sizeof(char*) * p.cnt);
    for (int i = 0; i < keepCnt; i++) {
        p.parts[i] = (char*)malloc(strlen(src[i]) + 1);
        strcpy(p.parts[i], src[i]);
    }
    p.parts[keepCnt] = (char*)malloc(strlen(add) + 1);
    strcpy(p.parts[keepCnt], add);
    return p;
}

// 忠实移植 Python 的增量构造：q 初始 [[s[0]]]，逐字符扩展
char*** partition(const char* s, int* returnSize, int** returnColumnSizes) {
    int n = (int)strlen(s);
    Part* q = (Part*)malloc(sizeof(Part));
    int qn = 1;
    q[0].cnt = 1;
    q[0].parts = (char**)malloc(sizeof(char*));
    q[0].parts[0] = (char*)malloc(2);
    q[0].parts[0][0] = s[0]; q[0].parts[0][1] = 0;   // s[0] 只是首字符

    for (int i = 1; i < n; i++) {
        Part* newq = NULL; int nn = 0, cap = 0;
        char ch[2] = { s[i], 0 };
        for (int a = 0; a < qn; a++) {
            Part* arr = &q[a];
            char* cur = concatStr(arr->parts[arr->cnt - 1], ch);
            // 未到末尾，或 cur 本身回文，则把最后一段合并进 cur
            if (i < n - 1 || isPal(cur)) {
                if (nn == cap) { cap = cap ? cap * 2 : 4; newq = (Part*)realloc(newq, sizeof(Part) * cap); }
                newq[nn++] = makePart(arr->parts, arr->cnt - 1, cur);
            }
            // 最后一段本身回文，则单独成一项
            if (isPal(arr->parts[arr->cnt - 1])) {
                if (nn == cap) { cap = cap ? cap * 2 : 4; newq = (Part*)realloc(newq, sizeof(Part) * cap); }
                newq[nn++] = makePart(arr->parts, arr->cnt, ch);
            }
            free(cur);
        }
        for (int a = 0; a < qn; a++) {
            for (int k = 0; k < q[a].cnt; k++) free(q[a].parts[k]);
            free(q[a].parts);
        }
        free(q);
        q = newq; qn = nn;
    }

    char*** res = (char***)malloc(sizeof(char**) * (qn > 0 ? qn : 1));
    int* col = (int*)malloc(sizeof(int) * (qn > 0 ? qn : 1));
    for (int a = 0; a < qn; a++) {
        res[a] = (char**)malloc(sizeof(char*) * q[a].cnt);
        for (int k = 0; k < q[a].cnt; k++) res[a][k] = q[a].parts[k];
        col[a] = q[a].cnt;
        free(q[a].parts);
    }
    free(q);
    *returnSize = qn; *returnColumnSizes = col;
    return res;
}
