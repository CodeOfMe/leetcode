// 754. Reach a Number
import java.util.*;
class Solution {
    public int reachNumber(int target) {
        // 贪心：每次多走一步 step，pos 累加 step。当 pos >= target 且 (pos-target) 为偶数时收敛。
        target = Math.abs(target); // 取绝对值
        int pos = 0, step = 0;
        while (pos < target || (pos - target) % 2 != 0) {
            step++;
            pos += step;
        }
        return step;
    }
}
