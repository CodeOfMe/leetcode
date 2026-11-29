// 187. Repeated DNA Sequences
#include "common.h"
#include <stdio.h>

// 用开放寻址线性探测哈希表记录滑动窗口里的 10 字子串，统计出现次数
typedef struct {
    char keys[8192][11];
    int  vals[8192];  // -1 表示空槽
} HashSet;

static unsigned long hash_str(const char* s) {
    unsigned long h = 5381;
    while (*s) h = h * 33 + (unsigned char)(*s++);
    return h & 8191;
}

static void hs_insert(HashSet* hs, const char* key) {
    unsigned long p = hash_str(key);
    while (hs->vals[p] != -1) {
        if (strcmp(hs->keys[p], key) == 0) { hs->vals[p]++; return; }
        p = (p + 1) & 8191;
    }
    strcpy(hs->keys[p], key);
    hs->vals[p] = 1;
}

static int hs_get(HashSet* hs, const char* key) {
    unsigned long p = hash_str(key);
    while (hs->vals[p] != -1) {
        if (strcmp(hs->keys[p], key) == 0) return hs->vals[p];
        p = (p + 1) & 8191;
    }
    return -1;
}

char** findRepeatedDnaSequences(char* s, int* returnSize) {
    HashSet* hs = (HashSet*)malloc(sizeof(HashSet));
    for (int i = 0; i < 8192; i++) hs->vals[i] = -1;
    int len = (int)strlen(s);
    *returnSize = 0;
    char** res = (char**)malloc(sizeof(char*) * (len + 1));
    if (len < 10) return res;
    // 滑动窗口：依次取出每个长度 10 的子串 s[i:i+10] 插入哈希表计数
    char cur[11];
    int cnt = len - 9;  // 共有 len-9 个长度 10 的子串
    for (int i = 0; i < cnt; i++) {
        strncpy(cur, s + i, 10);
        cur[10] = 0;
        hs_insert(hs, cur);
    }
    // 收集所有出现次数 >1 的串（按插入顺序去重）
    HashSet* seen = (HashSet*)malloc(sizeof(HashSet));
    for (int i = 0; i < 8192; i++) seen->vals[i] = -1;
    for (int i = 0; i < 8192; i++) {
        if (hs->vals[i] > 1) {
            // 简单去重：seen 记录已加入
            if (hs_get(seen, hs->keys[i]) == -1) {
                hs_insert(seen, hs->keys[i]);
                res[(*returnSize)++] = strdup(hs->keys[i]);
            }
        }
    }
    free(hs); free(seen);
    return res;
}
