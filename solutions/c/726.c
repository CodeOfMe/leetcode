// 726. Number of Atoms
#include "common.h"

// 用字典（线性查找的键值数组）存储元素名及其个数，对应 Python 的 defaultdict(int)
typedef struct {
    char** names;
    long long* counts;
    int n, cap;
} Dict;

static void dict_add(Dict* d, const char* name, long long v) {
    for (int i = 0; i < d->n; i++) {
        if (strcmp(d->names[i], name) == 0) { d->counts[i] += v; return; }
    }
    if (d->n == d->cap) {
        d->cap = d->cap ? d->cap * 2 : 16;
        d->names = (char**)realloc(d->names, sizeof(char*) * d->cap);
        d->counts = (long long*)realloc(d->counts, sizeof(long long) * d->cap);
    }
    int ll = (int)strlen(name);
    char* cp = (char*)malloc(ll + 1);
    memcpy(cp, name, ll + 1);
    d->names[d->n] = cp;
    d->counts[d->n] = v;
    d->n++;
}

static int cmpStr(const void* a, const void* b) {
    return strcmp(*(const char* const*)a, *(const char* const*)b);
}

char* countOfAtoms(char* formula) {
    // 系数 coeff、系数栈、当前元素名 elem、当前计数 cnt，整体逆序遍历 formula
    long long coeff = 1, cnt = 0, pow10 = 1;
    long long stack[512]; int stop = -1;
    char elem[16]; int elen = 0; elem[0] = '\0';

    Dict dic; dic.names = NULL; dic.counts = NULL; dic.n = 0; dic.cap = 0;

    int len = (int)strlen(formula);
    for (int idx = len - 1; idx >= 0; idx--) {
        char c = formula[idx];
        if (c >= '0' && c <= '9') {
            // 数字：累加到当前计数（逆序，按 10 的幂相加）
            cnt += (c - '0') * pow10;
            pow10 *= 10;
        } else if (c == ')') {
            // 右括号：系数压栈并更新当前系数
            stack[++stop] = cnt;
            coeff *= cnt;
            pow10 = 1; cnt = 0;
        } else if (c == '(') {
            // 左括号：弹出栈顶作为当前系数的除数
            coeff /= stack[stop--];
            pow10 = 1; cnt = 0;
        } else if (c >= 'A' && c <= 'Z') {
            // 大写字母：元素名结束，存储累积的元素个数
            elem[elen++] = c;
            elem[elen] = '\0';
            // key 是 elem 的逆序（还原正确元素名）
            char key[16];
            for (int t = 0; t < elen; t++) key[t] = elem[elen - 1 - t];
            key[elen] = '\0';
            dict_add(&dic, key, (cnt ? cnt : 1) * coeff);
            elen = 0; elem[0] = '\0';
            pow10 = 1; cnt = 0;
        } else if (c >= 'a' && c <= 'z') {
            // 小写字母：继续构建当前元素名
            elem[elen++] = c;
            elem[elen] = '\0';
        }
    }

    // 将元素按字母顺序输出：元素名 + (个数 > 1 时输出个数)
    // 先对 names 排序
    char** sorted = (char**)malloc(sizeof(char*) * (dic.n > 0 ? dic.n : 1));
    memcpy(sorted, dic.names, sizeof(char*) * dic.n);
    qsort(sorted, dic.n, sizeof(char*), cmpStr);

    // 估算结果缓冲区大小
    char* out = (char*)malloc(dic.n * 32 + 1);
    int olen = 0;
    for (int i = 0; i < dic.n; i++) {
        // 找到该 name 对应的 count
        long long v = 0;
        for (int t = 0; t < dic.n; t++) if (strcmp(dic.names[t], sorted[i]) == 0) { v = dic.counts[t]; break; }
        int l = (int)strlen(sorted[i]);
        memcpy(out + olen, sorted[i], l); olen += l;
        if (v > 1) olen += sprintf(out + olen, "%lld", v);
    }
    out[olen] = '\0';

    free(sorted);
    free(dic.names);
    free(dic.counts);
    return out;
}
