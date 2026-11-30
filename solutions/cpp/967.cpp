// 967. 连续差相同的数字 (Numbers With Same Consecutive Differences)
#include "common.h"

class Solution {
public:
    vector<int> numsSameConsecDiff(int n, int k) {
        unordered_set<int> q;
        for (int i = 0; i < 10; i++) q.insert(i); // 初始集合 0..9

        for (int step = 0; step < n - 1; step++) { // 构造长度为 N 的数
            unordered_set<int> nw;
            for (int num : q) {
                int last = num % 10;
                if (num && 0 <= last + k && last + k <= 9)
                    nw.insert(num * 10 + last + k);
                if (num && 0 <= last - k && last - k <= 9)
                    nw.insert(num * 10 + last - k);
            }
            q = nw;
        }
        return vector<int>(q.begin(), q.end());
    }
};
