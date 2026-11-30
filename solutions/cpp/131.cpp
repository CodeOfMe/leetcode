// 131. Palindrome Partitioning
#include "common.h"

class Solution {
public:
    // 判断字符串是否回文
    static bool isPal(const string& s) {
        int l = 0, r = (int)s.size() - 1;
        while (l < r) { if (s[l] != s[r]) return false; l++; r--; }
        return true;
    }

    // 忠实移植 Python 的增量构造：q 初始 [[s[0]]]，逐字符扩展
    vector<vector<string>> partition(string s) {
        int n = (int)s.size();
        vector<vector<string>> q;
        q.push_back({string(1, s[0])});   // q = [[s[0]]]

        for (int i = 1; i < n; i++) {
            vector<vector<string>> newq;
            for (auto& arr : q) {
                string cur = arr.back() + s[i];
                // 未到末尾，或 cur 本身回文，则把最后一段合并进 cur
                if (i < n - 1 || isPal(cur)) {
                    vector<string> t(arr.begin(), arr.end() - 1);
                    t.push_back(cur);
                    newq.push_back(t);
                }
                // 最后一段本身回文，则单独成一项
                if (isPal(arr.back())) {
                    vector<string> t = arr;
                    t.push_back(string(1, s[i]));
                    newq.push_back(t);
                }
            }
            q = newq;
        }
        return q;
    }
};
