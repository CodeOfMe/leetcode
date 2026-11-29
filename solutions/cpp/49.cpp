// 49. Group Anagrams
#include "common.h"
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // 用排序后的字符串作为分组键，与原 Python 的 ''.join(sorted(s)) 一致
        unordered_map<string, vector<string>> dic;
        for (string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());
            dic[key].push_back(s);
        }
        vector<vector<string>> res;
        for (auto& kv : dic) res.push_back(kv.second);
        return res;
    }
};
