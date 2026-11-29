// 390. Elimination Game
#include "common.h"
class Solution {
public:
    // 数学模拟：head 为剩余序列首项，left 表示本轮从左删，step 为公差
    int lastRemaining(int n) {
        int head = 1, left = 1, step = 1, remaining = n;
        while (remaining > 1) {
            if (left || remaining % 2) head += step;
            left = 1 - left;
            step *= 2;
            remaining /= 2;
        }
        return head;
    }
};
