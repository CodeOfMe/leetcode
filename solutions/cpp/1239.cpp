// 1239. Maximum Length of a Concatenation of String with Unique Characters
#include "common.h"

class Solution {
    // 把字符串编码成 26 位掩码；若自身含重复字符则返回 -1（对应 Python 的 filter）
    static int toMask(const string& s, int& len) {
        int mask = 0;
        len = 0;
        for (char c : s) {
            int bit = 1 << (c - 'a');
            if (mask & bit) return -1;
            mask |= bit;
            len++;
        }
        return mask;
    }

public:
    int maxLength(vector<string>& arr) {
        // 初始化队列，包含空字符串（用掩码 + 长度表示）
        vector<pair<int, int>> bfs;
        bfs.push_back({0, 0});

        for (auto& b : arr) {
            int blen;
            int mres = toMask(b, blen);
            if (mres < 0) continue;           // 过滤掉含重复字符的字符串
            int bmask = mres;

            // bfs += [a + b for a in bfs if not set(a) & set(b)]
            int cur = (int)bfs.size();
            for (int j = 0; j < cur; j++) {
                if (bfs[j].first & bmask) continue; // 有交集则不能拼接
                bfs.push_back({bfs[j].first | bmask, bfs[j].second + blen});
            }
        }

        int res = 0; // 返回最长字符串的长度
        for (auto& p : bfs) res = std::max(res, p.second);
        return res;
    }
};
