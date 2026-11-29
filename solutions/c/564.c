// 564. Find the Closest Palindrome
#include "common.h"

// 生成候选回文数：长度相同（由前缀 +/-1 构造）与长度 +/-1（10^k +/-1），
// 取与原数差最小者；差相同取更小的候选
static long long pow10ll(int k) {
    long long r = 1;
    for (int i = 0; i < k; i++) r *= 10;
    return r;
}

// 构造 start + reverse(start[:-1] 或 start) 形式的回文候选
static void buildPal(long long start, int K, char* out) {
    char startStr[24];
    sprintf(startStr, "%lld", start);
    int slen = (int)strlen(startStr);
    strcpy(out, startStr);
    int pos = slen;
    // 奇数长度去掉末位再镜像，偶数长度直接镜像整个前缀
    int mirrorFrom = (K % 2) ? slen - 1 : slen;
    for (int i = mirrorFrom - 1; i >= 0; i--) out[pos++] = startStr[i];
    out[pos] = '\0';
}

char* nearestPalindromic(char* S) {
    int K = (int)strlen(S);
    long long orig = strtoll(S, NULL, 10);

    char candidates[8][24];
    int cc = 0;
    // 基本候选：10^(K-1) 与 10^K 各 +/-1
    int ks[2] = {K - 1, K};
    int ds[2] = {-1, 1};
    for (int a = 0; a < 2; a++)
        for (int b = 0; b < 2; b++)
            sprintf(candidates[cc++], "%lld", pow10ll(ks[a]) + ds[b]);

    // 前缀候选：前 (K+1)/2 位构成的整数 P，取 P-1, P, P+1 构造回文
    int plen = (K + 1) / 2;
    char prefix[24];
    memcpy(prefix, S, plen);
    prefix[plen] = '\0';
    long long P = strtoll(prefix, NULL, 10);
    long long starts[3] = {P - 1, P, P + 1};
    for (int i = 0; i < 3; i++) buildPal(starts[i], K, candidates[cc++]);

    char* ans = NULL;
    long long ansVal = 0, ansDelta = 0;
    for (int i = 0; i < cc; i++) {
        char* cand = candidates[i];
        if (strcmp(cand, S) == 0) continue;          // 排除与原数相同
        if (strncmp(cand, "00", 2) == 0) continue;   // 排除非法前导零
        long long val = strtoll(cand, NULL, 10);
        long long delta = llabs(orig - val);
        if (ans == NULL || delta < ansDelta ||
            (delta == ansDelta && val < ansVal)) {
            ans = cand;
            ansVal = val;
            ansDelta = delta;
        }
    }
    char* out = (char*)malloc(strlen(ans) + 1);
    strcpy(out, ans);
    return out;
}
