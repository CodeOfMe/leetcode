// 301. Remove Invalid Parentheses
#include "common.h"

// 与 Python 解法一致：用集合按字符逐层扩展并去重状态。
// 状态为 (构造串 st, 待删左括号 l, 待删右括号 r, 当前左括号数 lCur, 当前右括号数 rCur)。
// 注意：在同一层，括号计数 lCur/rCur 与待删数完全由结果串 st 决定，
// 故按 st 字符串去重等价于 Python 里按整个元组去重。

typedef struct { char* s; int l, r, lCur, rCur; } State;

// 开放寻址字符串集合（FNV-1a 哈希），用于按字符串去重
static unsigned long long str_hash(const char* s) {
    unsigned long long h = 1469598103934665603ULL;
    for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211ULL; }
    return h;
}
static void ss_init(char** tbl, int cap) { for (int i = 0; i < cap; i++) tbl[i] = NULL; }
static int ss_add(char** tbl, int cap, const char* s) {
    unsigned long long h = str_hash(s) % (unsigned long long)cap;
    while (tbl[h] != NULL) {
        if (strcmp(tbl[h], s) == 0) return 0; // 已存在
        h = (h + 1) % (unsigned long long)cap;
    }
    tbl[h] = strdup(s);
    return 1;
}

static char* append_char(const char* base, char c) {
    int len = (int)strlen(base);
    char* a = (char*)malloc(len + 2);
    strcpy(a, base);
    a[len] = c;
    a[len + 1] = 0;
    return a;
}

char** removeInvalidParentheses(char* s, int* returnSize) {
    int l = 0, r = 0;
    // 先扫描统计需要移除的左、右括号数量
    for (char* p = s; *p; p++) {
        char c = *p;
        if (c != '(' && c != ')') continue;   // 字母直接保留，跳过
        if (c == '(') l++;
        else if (l) l--;
        else r++;
    }
    int n = (int)strlen(s);
    int cap = 1 << 16;

    State* q = (State*)malloc(sizeof(State) * cap);
    int qn = 0;
    q[qn].s = strdup(""); q[qn].l = l; q[qn].r = r; q[qn].lCur = 0; q[qn].rCur = 0; qn++;

    for (int idx = 0; idx < n; idx++) {
        char c = s[idx];
        char** tbl = (char**)malloc(sizeof(char*) * cap);
        ss_init(tbl, cap);
        State* nq = (State*)malloc(sizeof(State) * cap);
        int nn = 0;
        for (int k = 0; k < qn; k++) {
            State* st = &q[k];
            if (c == '(') {
                char* a = append_char(st->s, '(');
                if (ss_add(tbl, cap, a)) {
                    nq[nn].s = a; nq[nn].l = st->l; nq[nn].r = st->r;
                    nq[nn].lCur = st->lCur + 1; nq[nn].rCur = st->rCur; nn++;
                } else free(a);
                if (st->l > 0) {
                    char* b = strdup(st->s);
                    if (ss_add(tbl, cap, b)) {
                        nq[nn].s = b; nq[nn].l = st->l - 1; nq[nn].r = st->r;
                        nq[nn].lCur = st->lCur; nq[nn].rCur = st->rCur; nn++;
                    } else free(b);
                }
            } else if (c == ')') {
                char* a = append_char(st->s, ')');
                if (ss_add(tbl, cap, a)) {
                    nq[nn].s = a; nq[nn].l = st->l; nq[nn].r = st->r;
                    if (st->lCur > 0) { nq[nn].lCur = st->lCur - 1; nq[nn].rCur = st->rCur; }
                    else { nq[nn].lCur = st->lCur; nq[nn].rCur = st->rCur + 1; }
                    nn++;
                } else free(a);
                if (st->r > 0) {
                    char* b = strdup(st->s);
                    if (ss_add(tbl, cap, b)) {
                        nq[nn].s = b; nq[nn].l = st->l; nq[nn].r = st->r - 1;
                        nq[nn].lCur = st->lCur; nq[nn].rCur = st->rCur; nn++;
                    } else free(b);
                }
            } else {
                char* a = append_char(st->s, c);
                if (ss_add(tbl, cap, a)) {
                    nq[nn].s = a; nq[nn].l = st->l; nq[nn].r = st->r;
                    nq[nn].lCur = st->lCur; nq[nn].rCur = st->rCur; nn++;
                } else free(a);
            }
        }
        for (int k = 0; k < qn; k++) free(q[k].s);
        free(q); free(tbl);
        q = nq; qn = nn;
    }

    // 收集满足条件的字符串（再按字符串去重）
    char** out = (char**)malloc(sizeof(char*) * (qn > 0 ? qn : 1));
    char** otbl = (char**)malloc(sizeof(char*) * cap);
    ss_init(otbl, cap);
    int cnt = 0;
    for (int k = 0; k < qn; k++) {
        if (q[k].l == 0 && q[k].r == 0 && q[k].lCur == 0 && q[k].rCur == 0) {
            if (ss_add(otbl, cap, q[k].s)) out[cnt++] = strdup(q[k].s);
        }
    }
    for (int k = 0; k < qn; k++) free(q[k].s);
    free(q); free(otbl);
    *returnSize = cnt;
    return out;
}
