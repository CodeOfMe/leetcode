// 1255. Maximum Score Words Formed by Letters
#include "common.h"
class Solution {
    // 回溯 DFS：每个单词跳过或选取（剩余字母足够时）；use 为空或单词耗尽即停
    int dfs(vector<string>& words, vector<int>& score, array<int,26> use, int i) {
        bool any = false;
        for (int k = 0; k < 26; k++) if (use[k] > 0) { any = true; break; }
        if (!any || i >= (int)words.size()) return 0;
        int skip = dfs(words, score, use, i + 1);
        int take = 0;
        array<int,26> need = use;
        bool formable = true;
        int sc = 0;
        for (char c : words[i]) {
            int k = c - 'a';
            if (need[k] == 0) { formable = false; break; }
            need[k]--;
            sc += score[k];
        }
        if (formable) take = sc + dfs(words, score, need, i + 1);
        return max(skip, take);
    }
public:
    int maxScoreWords(vector<string>& words, string letters, vector<int>& score) {
        array<int,26> use{};
        for (char c : letters) use[c - 'a']++;
        return dfs(words, score, use, 0);
    }
};
