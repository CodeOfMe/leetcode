// 995. Minimum Number of K Consecutive Bit Flips
#include "common.h"
class Solution {
public:
    int minKBitFlips(vector<int>& a, int k) {
        // 用队列 q 记录每个翻转区间的结束位置；队列长度奇偶决定当前位置是否被翻转。
        deque<int> q;
        int res = 0;
        for (int i = 0; i < (int)a.size(); i++) {
            if (q.size() % 2 != 0 && a[i] == 1 || (q.size() % 2 == 0 && a[i] == 0)) {
                res += 1;
                q.push_back(i + k - 1);
            }
            if (!q.empty() && q.front() == i) q.pop_front();
            if (!q.empty() && q.back() >= (int)a.size()) return -1;
        }
        return res;
    }
};
