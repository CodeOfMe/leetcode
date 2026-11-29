// 140. Word Break II
#include "common.h"

// 单词集合：排序数组 + 二分查找，模拟 Python 的 set 成员判断
static bool inWords(char** words, int wn, const char* sub) {
    int l = 0, r = wn - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        int c = strcmp(words[m], sub);
        if (c == 0) return true;
        if (c < 0) l = m + 1; else r = m - 1;
    }
    return false;
}

// 取子串 s[i:j]（含 i 不含 j）
static char* substr(char* s, int i, int j) {
    int len = j - i;
    char* sub = (char*)malloc(len + 1);
    memcpy(sub, s + i, len); sub[len] = 0;
    return sub;
}

// seq 与 word 用空格拼接；seq 为空则直接是 word（对应 Python 的 seq and seq+" "+word or word）
static char* joinSeq(const char* seq, const char* word) {
    if (seq[0] == 0) {
        char* r = (char*)malloc(strlen(word) + 1);
        strcpy(r, word); return r;
    }
    int ls = strlen(seq), lw = strlen(word);
    char* r = (char*)malloc(ls + 1 + lw + 1);
    memcpy(r, seq, ls); r[ls] = ' '; memcpy(r + ls + 1, word, lw); r[ls + 1 + lw] = 0;
    return r;
}

// 判断 s 是否可分割（breakable）
static bool breakable(char* s, char** words, int wn) {
    int n = (int)strlen(s);
    int* rightmosts = (int*)malloc(sizeof(int) * (n + 2));
    int rc = 1; rightmosts[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int k = 0; k < rc; k++) {
            char* sub = substr(s, rightmosts[k], i);
            bool hit = inWords(words, wn, sub);
            free(sub);
            if (hit) {
                rightmosts[rc++] = i;
                if (i == n) { free(rightmosts); return true; }
                break;
            }
        }
    }
    free(rightmosts);
    return false;
}

// 一个 BFS 状态：(seq, i)
typedef struct { char* seq; int i; } State;

char** wordBreak(char* s, char** wordDict, int wordDictSize, int* returnSize) {
    // 排序 wordDict 以便二分
    for (int i = 0; i < wordDictSize; i++)
        for (int j = i + 1; j < wordDictSize; j++)
            if (strcmp(wordDict[i], wordDict[j]) > 0) {
                char* t = wordDict[i]; wordDict[i] = wordDict[j]; wordDict[j] = t;
            }

    int n = (int)strlen(s);
    char** res = NULL; int resN = 0, resCap = 0;

    if (breakable(s, wordDict, wordDictSize)) {
        // q 初始 [("", 0)]
        State* q = (State*)malloc(sizeof(State));
        int qn = 1; q[0].seq = (char*)malloc(1); q[0].seq[0] = 0; q[0].i = 0;

        for (int j = 1; j <= n; j++) {
            // new 初始为 q 的拷贝；每个状态最多再追加一个，故容量 2*qn
            State* newq = (State*)malloc(sizeof(State) * (2 * qn > 0 ? 2 * qn : 1));
            int nn = 0;
            for (int k = 0; k < qn; k++) {
                newq[nn].seq = (char*)malloc(strlen(q[k].seq) + 1);
                strcpy(newq[nn].seq, q[k].seq);
                newq[nn].i = q[k].i; nn++;
            }
            for (int k = 0; k < qn; k++) {
                char* sub = substr(s, q[k].i, j);
                if (inWords(wordDict, wordDictSize, sub)) {
                    char* joined = joinSeq(q[k].seq, sub);
                    if (j == n) {
                        if (resN == resCap) { resCap = resCap ? resCap * 2 : 4; res = (char**)realloc(res, sizeof(char*) * resCap); }
                        res[resN++] = joined;
                    } else {
                        newq[nn].seq = joined; newq[nn].i = j; nn++;
                    }
                } else {
                    free(sub);
                }
            }
            // 释放旧 q 的 seq
            for (int k = 0; k < qn; k++) free(q[k].seq);
            free(q);
            q = newq; qn = nn;
        }
        for (int k = 0; k < qn; k++) free(q[k].seq);
        free(q);
    }

    *returnSize = resN;
    return res;
}
