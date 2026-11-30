// 336. Palindrome Pairs
#include "common.h"

class Solution {
public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        // 建立单词 -> 下标映射（后出现者覆盖，等价 Python 字典推导）
        unordered_map<string, int> index;
        for (int i = 0; i < (int)words.size(); i++) index[words[i]] = i;

        vector<vector<int>> res;
        for (int i = 0; i < (int)words.size(); i++) {
            string& w = words[i];
            for (int j = 0; j <= (int)w.size(); j++) {
                string pre = w.substr(0, j);
                string suf = w.substr(j);

                // 前半是回文：反转后半查表
                string rpre = pre; reverse(rpre.begin(), rpre.end());
                if (rpre == pre) {
                    string rsuf = suf; reverse(rsuf.begin(), rsuf.end());
                    if (rsuf != w && index.count(rsuf))
                        res.push_back({index[rsuf], i});
                }

                // 后半是回文且不是整个串：反转前半查表
                if (j != (int)w.size()) {
                    string rsuf2 = suf; reverse(rsuf2.begin(), rsuf2.end());
                    if (rsuf2 == suf) {
                        if (rpre != w && index.count(rpre))
                            res.push_back({i, index[rpre]});
                    }
                }
            }
        }
        return res;
    }
};
