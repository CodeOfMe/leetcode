// 843. Guess the Word
#include "common.h"

// Master 是 LeetCode 提供的交互接口，这里给出最小自洽定义以便单文件编译
typedef struct Master { int (*guess)(struct Master*, char*); } Master;

// 统计两个词相同位置相同字符的个数
static int match_count(const char* a, const char* b) {
    int m = 0;
    for (int i = 0; a[i] && b[i]; i++) if (a[i] == b[i]) m++;
    return m;
}

// 每次从候选词中选“与其它候选词完全不匹配次数最少”的词去猜，
// 再根据返回的匹配数把候选词过滤为匹配数相同的词。
int findSecretWord(char** wordlist, int wordlistSize, Master* master) {
    int n = 0;
    int* cand = (int*)malloc(sizeof(int) * wordlistSize);
    int csize = wordlistSize;
    for (int i = 0; i < wordlistSize; i++) cand[i] = i;

    while (n < 6) {
        // 统计每个候选词与其它候选词完全不匹配的次数（对应 permutations 有序对）
        int* cnt = (int*)calloc(csize, sizeof(int));
        for (int a = 0; a < csize; a++)
            for (int b = 0; b < csize; b++)
                if (a != b && match_count(wordlist[cand[a]], wordlist[cand[b]]) == 0)
                    cnt[a]++;
        // 选不匹配次数最少的候选词作为猜测（取第一个最小，对应 Python min）
        int best = 0;
        for (int a = 1; a < csize; a++) if (cnt[a] < cnt[best]) best = a;
        int guess_idx = cand[best];
        n = master->guess(master, wordlist[guess_idx]);
        // 过滤：只保留与猜测词匹配数等于 n 的候选词
        int nsz = 0;
        for (int a = 0; a < csize; a++)
            if (match_count(wordlist[cand[a]], wordlist[guess_idx]) == n)
                cand[nsz++] = cand[a];
        csize = nsz;
        free(cnt);
    }
    free(cand);
    return n;
}
