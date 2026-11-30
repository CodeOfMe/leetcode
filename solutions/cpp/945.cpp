// 945. Minimum Increment to Make Array Unique
#include "common.h"
class Solution {
public:
    // 算法思路：用最小堆按升序处理每个数；used 记录已占用的数；
    // empty 是 [0,80000) 中未被原始数组占用的数（降序存放，末尾即最小可用空位）。
    // 弹出 num 时若未占用则标记；否则从 empty 末尾找一个 >= num 的空位填补，累加移动次数。
    int minIncrementForUnique(vector<int>& A) {
        if (A.empty()) return 0;
        const int MAXV = 80000;
        unordered_set<int> st(A.begin(), A.end());
        unordered_set<int> used;
        priority_queue<int, vector<int>, greater<int>> heap(A.begin(), A.end());
        vector<int> empty;
        for (int i = 0; i < MAXV; i++) if (!st.count(i)) empty.push_back(i);
        reverse(empty.begin(), empty.end()); // 降序，末尾为最小可用空位
        int move = 0;
        while (!heap.empty()) {
            int num = heap.top(); heap.pop();
            if (!used.count(num)) {
                used.insert(num);
            } else {
                while (!empty.empty() && empty.back() < num) empty.pop_back();
                move += empty.back() - num;
                heap.push(empty.back());
                empty.pop_back();
            }
        }
        return move;
    }
};
