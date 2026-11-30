// 770. Basic Calculator IV
#include "common.h"

// 忠实移植 python 解法：多项式用有序项列表表示，递归下降按运算符优先级解析。
// 一个项 Term = 变量名列表(升序) + 系数；多项式 Poly 是按长度降序、同长按字典序升序排列的项序列。

#define MAXV 64
#define MAXNAME 32

typedef struct { char v[MAXV][MAXNAME]; int vn; int c; } Term;
typedef struct { Term* t; int n, cap; } Poly;

static Poly* pnew(void) {
    Poly* p = (Poly*)malloc(sizeof(Poly));
    p->n = 0; p->cap = 64;
    p->t = (Term*)malloc(sizeof(Term) * 64);
    return p;
}
static void padd(Poly* p, Term tm) {
    if (p->n == p->cap) { p->cap *= 2; p->t = (Term*)realloc(p->t, sizeof(Term) * p->cap); }
    p->t[p->n++] = tm;
}

// 列表比较：返回 -1 表示 A 排在 B 前，0 相等，1 表示 B 在前
static int cmpl(const Term* A, const Term* B) {
    if (A->vn > B->vn) return -1;
    if (A->vn < B->vn) return 1;
    for (int k = 0; k < A->vn; k++) {
        int s = strcmp(A->v[k], B->v[k]);
        if (s < 0) return -1;
        if (s > 0) return 1;
    }
    return 0;
}
static Poly* addp(const Poly* p, const Poly* q) {
    Poly* r = pnew();
    int i = 0, j = 0;
    while (i < p->n && j < q->n) {
        int c = cmpl(&p->t[i], &q->t[j]);
        if (c == 0) {
            int co = p->t[i].c + q->t[j].c;
            if (co != 0) { Term tm = p->t[i]; tm.c = co; padd(r, tm); }
            i++; j++;
        } else if (c < 0) { padd(r, p->t[i]); i++; }
        else { padd(r, q->t[j]); j++; }
    }
    while (i < p->n) padd(r, p->t[i++]);
    while (j < q->n) padd(r, q->t[j++]);
    return r;
}
static Poly* negp(const Poly* p) {
    Poly* r = pnew();
    for (int i = 0; i < p->n; i++) { Term tm = p->t[i]; tm.c = -tm.c; padd(r, tm); }
    return r;
}
static Poly* subp(const Poly* p, const Poly* q) {
    Poly* n = negp(q); Poly* r = addp(p, n); free(n); return r;
}
static void sortnames(char arr[][MAXNAME], int n) {
    for (int i = 1; i < n; i++) {
        char tmp[MAXNAME]; strcpy(tmp, arr[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(arr[j], tmp) > 0) { strcpy(arr[j + 1], arr[j]); j--; }
        strcpy(arr[j + 1], tmp);
    }
}
static Poly* multp(const Poly* p, const Poly* q) {
    Poly* r = pnew();
    for (int a = 0; a < p->n; a++)
        for (int b = 0; b < q->n; b++) {
            Term tm; tm.vn = p->t[a].vn + q->t[b].vn;
            for (int k = 0; k < p->t[a].vn; k++) strcpy(tm.v[k], p->t[a].v[k]);
            for (int k = 0; k < q->t[b].vn; k++) strcpy(tm.v[p->t[a].vn + k], q->t[b].v[k]);
            sortnames(tm.v, tm.vn);
            tm.c = p->t[a].c * q->t[b].c;
            Poly* one = pnew(); padd(one, tm);
            Poly* nr = addp(r, one); free(r); free(one); r = nr;
        }
    return r;
}

static int prec(const char* c) {
    if (strcmp(c, ")") == 0) return 0;
    if (strcmp(c, "+") == 0 || strcmp(c, "-") == 0) return 1;
    return 2;
}

static char g_ts[1024][MAXNAME];
static int g_nt = 0;
static int g_i = 0;
static char** g_ev;
static int* g_ei;
static int g_nev = 0;

static int findvar(const char* name, int* out) {
    for (int k = 0; k < g_nev; k++)
        if (strcmp(g_ev[k], name) == 0) { *out = g_ei[k]; return 1; }
    return 0;
}
static int isnumtok(const char* t) { return t[0] >= '0' && t[0] <= '9'; }

static Poly* expr(int p) {
    Poly* v;
    const char* t0 = g_ts[g_i];
    if (strcmp(t0, "(") == 0) {
        g_i++; v = expr(0); g_i++;
    } else if (strcmp(t0, "-") == 0) {
        g_i++; Poly* inner = expr(3); v = negp(inner); free(inner);
    } else if (isnumtok(t0)) {
        if (strcmp(t0, "0") != 0) { v = pnew(); Term tm; tm.vn = 0; tm.c = atoi(t0); padd(v, tm); }
        else v = pnew();
    } else {
        int val;
        if (findvar(t0, &val)) {
            if (val != 0) { v = pnew(); Term tm; tm.vn = 0; tm.c = val; padd(v, tm); }
            else v = pnew();
        } else {
            v = pnew(); Term tm; tm.vn = 1; strcpy(tm.v[0], t0); tm.c = 1; padd(v, tm);
        }
    }
    while (g_i < g_nt - 2 && prec(g_ts[g_i + 1]) > p) {
        char* op = g_ts[g_i + 1];
        g_i += 2;
        Poly* v2 = expr(prec(op));
        Poly* nv;
        if (strcmp(op, "+") == 0) nv = addp(v, v2);
        else if (strcmp(op, "-") == 0) nv = subp(v, v2);
        else nv = multp(v, v2);
        free(v); free(v2); v = nv;
    }
    return v;
}

static void tokenize(const char* s) {
    int n = 0;
    int L = (int)strlen(s);
    for (int k = 0; k < L; ) {
        char c = s[k];
        if (c >= '0' && c <= '9') {
            int a = k; while (k < L && s[k] >= '0' && s[k] <= '9') k++;
            int len = k - a; strncpy(g_ts[n], s + a, len); g_ts[n][len] = '\0'; n++;
        } else if (c == '-' || c == '(' || c == ')' || c == '+' || c == '*') {
            g_ts[n][0] = c; g_ts[n][1] = '\0'; n++; k++;
        } else {
            int a = k;
            while (k < L && !(s[k] == '-' || s[k] == '(' || s[k] == ')' || s[k] == '+' ||
                              s[k] == '*' || (s[k] >= '0' && s[k] <= '9'))) k++;
            int len = k - a; strncpy(g_ts[n], s + a, len); g_ts[n][len] = '\0'; n++;
        }
    }
    g_nt = n;
}

char** basicCalculatorIV(char* s, char** evalvars, int evalvarsSize,
                         int* evalints, int evalintsSize, int* returnSize) {
    // 去除空格
    char clean[1024]; int cp = 0;
    for (int k = 0; s[k]; k++) if (s[k] != ' ') clean[cp++] = s[k];
    clean[cp] = '\0';
    g_ev = evalvars; g_ei = evalints; g_nev = evalvarsSize;
    tokenize(clean);
    g_i = 0;
    Poly* res = expr(3);

    // 转字符串：每个项写 "<coef> * <name1*name2...>"，全部拼接后去掉首尾的 '+' 和空格
    static char buf[65536]; int bpos = 0;
    for (int i = 0; i < res->n; i++) {
        Term* tm = &res->t[i];
        char term[MAXV * MAXNAME]; int tp = 0;
        if (tm->vn > 0) {
            for (int k = tm->vn - 1; k >= 0; k--) {
                if (k != tm->vn - 1) term[tp++] = '*';
                strcpy(term + tp, tm->v[k]); tp += (int)strlen(tm->v[k]);
            }
        }
        term[tp] = '\0';
        bpos += snprintf(buf + bpos, sizeof(buf) - bpos, "%d * %s", tm->c, term);
    }
    buf[bpos] = '\0';
    char* a = buf, * b = buf + bpos - 1;
    while (a <= b && (*a == '+' || *a == ' ')) a++;
    while (b >= a && (*b == '+' || *b == ' ')) b--;
    char* out = (char*)malloc((size_t)(b - a + 2));
    int idx = 0;
    for (char* p = a; p <= b; p++) out[idx++] = *p;
    out[idx] = '\0';

    char** ans = (char**)malloc(sizeof(char*));
    ans[0] = out;
    *returnSize = 1;
    free(res->t); free(res);
    return ans;
}
