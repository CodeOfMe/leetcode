// 1130. Minimum Cost Tree From Leaf Values
#include "common.h"
class Solution {
public:
    int mctFromLeafValues(vector<int>& A) {
        int res = 0;
        vector<int> stack = {INT_MAX}; // 哨兵，对应 float('inf')
        for (int a : A) {
            while (stack.back() <= a) { // 栈顶 <= 当前元素则弹出
                int mid = stack.back(); stack.pop_back();
                res += mid * min(stack.back(), a);
            }
            stack.push_back(a);
        }
        while (stack.size() > 2) { // 剩余元素继续累加
            int mid = stack.back(); stack.pop_back();
            res += mid * stack.back();
        }
        return res;
    }
};
