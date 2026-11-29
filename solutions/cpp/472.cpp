// 472. Concatenated Words
#include "common.h"
class Solution {
public:
    // 递归检查 w 能否由集合 st 中的其它单词拼接而成（忠实还原 Python 的 check）
    bool check(const string& w, unordered_set<string>& st) {
        if (st.count(w)) return true;
        for (int i = 1; i < (int)w.size(); i++) {
            if (st.count(w.substr(0, i)) && check(w.substr(i), st)) return true;
        }
        return false;
    }

    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        unordered_set<string> w_set(words.begin(), words.end());
        vector<string> res;
        for (const string& w : words) {
            w_set.erase(w);            // 移除当前单词
            if (check(w, w_set)) res.push_back(w);
            w_set.insert(w);           // 加回集合
        }
        return res;
    }
};
