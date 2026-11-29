// 691. Stickers to Spell Word
#include "common.h"
class Solution {
public:
    vector<int> cnt;
    int res;
    vector<string> sts;
    string tgt;

    // 带剪枝的 DFS：逐字符处理 target，必要时尝试一张能覆盖当前字符的贴纸
    void dfs(vector<int>& dic, int used, int i) {
        if (i == (int)tgt.size()) {
            res = min(res, used);
            return;
        }
        int ch = tgt[i] - 'a';
        if (dic[ch] >= cnt[ch]) {
            dfs(dic, used, i + 1);
        } else if (used < res - 1) {
            for (const string& s : sts) {
                if (s.find(tgt[i]) != string::npos) {
                    for (char c : s) dic[c - 'a']++;
                    dfs(dic, used + 1, i + 1);
                    for (char c : s) dic[c - 'a']--;  // 回溯
                }
            }
        }
    }

    int minStickers(vector<string>& stickers, string target) {
        sts = stickers; tgt = target;
        cnt.assign(26, 0);
        for (char c : target) cnt[c - 'a']++;
        res = INT_MAX;
        vector<int> dic(26, 0);
        dfs(dic, 0, 0);
        return res == INT_MAX ? -1 : res;
    }
};
