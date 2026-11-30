// 659. Split Array into Consecutive Subsequences
#include "common.h"

class Solution {
public:
    bool isPossible(vector<int>& nums) {
        // 忠实移植 Python 堆解法：小顶堆存 (n, l)，last 记录每个数字剩余次数。
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> heap;
        unordered_map<int,int> last;
        for (int num : nums) {
            last[num] += 1;
            if (!heap.empty() && heap.top().first <= num - 1) {
                if (heap.top().first < num - 1) return false;
                last[num - 1] -= 1;
                auto [n, l] = heap.top();
                heap.pop();
                if (l == -1) heap.push({num, -2});
                else heap.push({n + 1, l - 1});
            } else if (last[num - 1] == 0) {
                heap.push({num, -1});
            } else {
                last[num - 1] -= 1;
            }
        }
        return heap.empty();
    }
};
