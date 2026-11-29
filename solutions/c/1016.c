// 1016. Binary String With Substrings Representing 1 To N
#include "common.h"

static int cmp_ll(const void* a, const void* b) {
    long long x = *(const long long*)a, y = *(const long long*)b;
    return (x > y) - (x < y);
}
static bool binary_search_ll(const long long* arr, int n, long long t) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == t) return true;
        if (arr[mid] < t) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}

// 忠实还原 Python：收集 S 所有子串的二进制值（在 [1,N] 内），
// 再检查 1..N 是否全部出现。子串值随延长单调增，超过 N 即可停止。
bool queryString(char* S, int N) {
    int L = (int)strlen(S);
    long long* vals = (long long*)malloc(sizeof(long long) * (L * L + 1));
    int cnt = 0;
    for (int i = 0; i < L; i++) {
        long long v = 0;
        for (int j = i; j < L; j++) {
            v = v * 2 + (S[j] - '0');
            if (v > N) break;
            if (v >= 1) vals[cnt++] = v;
        }
    }
    qsort(vals, cnt, sizeof(long long), cmp_ll);
    bool ok = true;
    for (long long t = 1; t <= (long long)N; t++) {
        if (!binary_search_ll(vals, cnt, t)) { ok = false; break; }
    }
    free(vals);
    return ok;
}
