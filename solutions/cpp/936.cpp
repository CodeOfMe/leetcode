// 936. Stamping The Sequence
#include "common.h"

class Solution {
public:
    // 反向前向：每次找一个能与目标匹配的 stamp 窗口，将覆盖位置标 '*'
    bool okay(const string& s, const string& stamp) {
        bool ret = false;
        for (int i = 0; i < (int)stamp.size(); i++) {
            char c1 = s[i], c2 = stamp[i];
            if (c1 == '*') continue;
            else if (c1 != c2) return false;
            else ret = true;
        }
        return ret;
    }

    vector<int> movesToStamp(string stamp, string target) {
        string t(target.size(), '*');
        int move = 0, mx = 10 * (int)target.size();
        vector<int> arr;
        int m = (int)stamp.size(), n = (int)target.size();
        while (move < mx) {
            int pre = move;
            for (int i = 0; i <= n - m; i++) {
                if (okay(target.substr(i, m), stamp)) {
                    move++;
                    arr.push_back(i);
                    for (int k = 0; k < m; k++) target[i + k] = '*';
                }
            }
            if (target == t) { reverse(arr.begin(), arr.end()); return arr; }
            if (move == pre) break;
        }
        return {};  // 无法完成
    }
};
