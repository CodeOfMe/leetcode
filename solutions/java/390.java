// 390. Elimination Game
import java.util.*;
class Solution {
    // 数学模拟：head 为剩余序列首项，left 表示本轮从左删，step 为公差
    public int lastRemaining(int n) {
        int head = 1, left = 1, step = 1, remaining = n;
        while (remaining > 1) {
            if (left == 1 || remaining % 2 == 1) head += step;
            left = 1 - left;
            step *= 2;
            remaining /= 2;
        }
        return head;
    }
}
