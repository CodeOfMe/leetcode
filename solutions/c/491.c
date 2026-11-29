// 491. Non-decreasing Subsequences
#include "common.h"

// 忠实还原 Python：subs 为一个“子序列集合”，初始含空序列；
// 每来一个 num，把当前 subs 中“空或末尾<=num”的序列各追加 num 后并入集合，
// 集合自动去重。最终输出长度>=2 的序列。
// 这里用动态数组存每条子序列，并用线性查重模拟集合去重。
static int** g_seqs;   // 每条子序列的 int 数组指针
static int* g_seqlen;  // 每条子序列长度
static int g_cnt;      // 当前条数
static int g_cap;

static void push_empty(void) {
    g_cap = 64;
    g_seqs = (int**)malloc(sizeof(int*) * g_cap);
    g_seqlen = (int*)malloc(sizeof(int) * g_cap);
    g_cnt = 0;
}
static void add_seq(int* data, int len) {
    // 查重：与已有序列逐一比较
    for (int i = 0; i < g_cnt; i++) {
        if (g_seqlen[i] == len && memcmp(g_seqs[i], data, sizeof(int) * len) == 0) return;
    }
    if (g_cnt == g_cap) {
        g_cap *= 2;
        g_seqs = (int**)realloc(g_seqs, sizeof(int*) * g_cap);
        g_seqlen = (int*)realloc(g_seqlen, sizeof(int) * g_cap);
    }
    int* cp = (int*)malloc(sizeof(int) * (len > 0 ? len : 1));
    if (len > 0) memcpy(cp, data, sizeof(int) * len);
    g_seqs[g_cnt] = cp; g_seqlen[g_cnt] = len; g_cnt++;
}

int** findSubsequences(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    push_empty();
    int empty[1] = {0};
    add_seq(empty, 0);   // 空序列起步

    for (int idx = 0; idx < numsSize; idx++) {
        int num = nums[idx];
        int snapshot = g_cnt;   // 仅基于本轮开始前的集合生成新序列
        for (int s = 0; s < snapshot; s++) {
            int len = g_seqlen[s];
            if (len == 0 || g_seqs[s][len - 1] <= num) {
                int* cand = (int*)malloc(sizeof(int) * (len + 1));
                memcpy(cand, g_seqs[s], sizeof(int) * len);
                cand[len] = num;
                add_seq(cand, len + 1);
                free(cand);
            }
        }
    }

    // 过滤长度>=2
    int* outlen = (int*)malloc(sizeof(int) * (g_cnt > 0 ? g_cnt : 1));
    int outcnt = 0;
    for (int i = 0; i < g_cnt; i++) if (g_seqlen[i] >= 2) outlen[outcnt++] = i;
    int** res = (int**)malloc(sizeof(int*) * (outcnt > 0 ? outcnt : 1));
    int* cols = (int*)malloc(sizeof(int) * (outcnt > 0 ? outcnt : 1));
    for (int i = 0; i < outcnt; i++) {
        int si = outlen[i];
        res[i] = (int*)malloc(sizeof(int) * g_seqlen[si]);
        memcpy(res[i], g_seqs[si], sizeof(int) * g_seqlen[si]);
        cols[i] = g_seqlen[si];
    }
    *returnSize = outcnt;
    *returnColumnSizes = cols;
    free(outlen);
    return res;
}
