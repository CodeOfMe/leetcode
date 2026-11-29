// 1255. Maximum Score Words Formed by Letters
#include "common.h"

// 回溯 DFS：每个单词可跳过或选取（当剩余字母足够构成它）。
// use[26] 为剩余可用字母计数；对应 Python 的 Counter(use)。
static bool emptyUse(const int* use) {
    for (int k = 0; k < 26; k++) if (use[k] > 0) return false;
    return true;
}

static int dfs(char** words, int wordsSize, int* score, const int* use, int i) {
    if (emptyUse(use) || i >= wordsSize) return 0;   // use 为空或单词耗尽
    int skip = dfs(words, wordsSize, score, use, i + 1);
    int take = 0;
    int need[26];
    memcpy(need, use, sizeof(need));
    bool formable = true;
    int sc = 0;
    for (const char* p = words[i]; *p; p++) {
        int c = *p - 'a';
        if (need[c] == 0) { formable = false; break; }
        need[c]--;
        sc += score[c];
    }
    if (formable) take = sc + dfs(words, wordsSize, score, need, i + 1);
    return skip > take ? skip : take;
}

int maxScoreWords(char** words, int wordsSize, char* letters, int* score, int scoreSize) {
    (void)scoreSize;
    int use[26] = {0};
    for (const char* p = letters; *p; p++) use[*p - 'a']++;
    return dfs(words, wordsSize, score, use, 0);
}
