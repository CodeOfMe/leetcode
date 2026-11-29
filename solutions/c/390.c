// 390. Elimination Game
#include "common.h"

// 数学模拟：head 为剩余序列首项，left 表示本轮从左删，step 为公差。
// 从左删或剩余为奇数时首项前进 step；每轮 step 翻倍、剩余减半。
int lastRemaining(int n) {
    int head = 1, left = 1, step = 1, remaining = n;
    while (remaining > 1) {
        if (left || remaining % 2) head += step;  // 前进 step 步
        left = 1 - left;   // 翻转下一轮方向
        step *= 2;         // 步长翻倍
        remaining /= 2;    // 剩余减半（C 整除，remaining>0 与 Python // 一致）
    }
    return head;
}
