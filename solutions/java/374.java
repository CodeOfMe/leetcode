// 374. Guess Number Higher or Lower
import java.util.*;
class Solution {
    // guess 是评测方提供的 API：猜小返回 1，猜大返回 -1，猜中返回 0。
    // 单文件归档里放占位实现，使文件能通过编译。
    private int guess(int num) { return 0; }

    // 二分查找，忠实还原 Python 逻辑（m 为最后一次猜测值）。
    public int guessNumber(int n) {
        int l = 1, r = n, g = 1, m = 1;
        while (g != 0 && l <= r) {
            m = l + (r - l) / 2;
            g = guess(m);
            if (g == 1) l = m + 1;
            else r = m;
        }
        return m;
    }
}
