// 829. Consecutive Numbers Sum
import java.util.*;
class Solution {
    public int consecutiveNumbersSum(int n) {
        int cnt = 0;
        for (int d = 1; ; d++) {
            long diff = (long)d * (d - 1) / 2; // 前 d 项增量之和
            long nd = (long)n - diff;          // 剩余需均分给 d 项的部分
            if (nd <= 0) break;
            if (nd % d == 0) cnt++;
        }
        return cnt;
    }
}
