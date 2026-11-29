// 650. 2 Keys Keyboard
#include "common.h"

class Solution {
public:
    // 贪心模拟：cur 为当前 'A' 数量，copy 为剪贴板数量，steps 为操作数
    int minSteps(int n) {
        int cur = 1, copy = 0, steps = 0;
        while (cur != n) {
            if (copy < cur && (n - cur) % cur == 0)
                copy = cur;   // 执行复制
            else
                cur += copy;  // 执行粘贴
            steps += 1;
        }
        return steps;
    }
};
