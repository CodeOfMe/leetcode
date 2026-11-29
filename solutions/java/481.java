// 481. Magical String
import java.util.*;
class Solution {
    // 魔数串：初始 s="1"，two 交替决定追加 2 或 1；按 s[i] 决定追加个数，统计 1 的个数 cnt
    public int magicalString(int n) {
        if (n <= 0) return 0;
        int cnt = 0;
        StringBuilder s = new StringBuilder("1");
        boolean two = true;
        for (int i = 0; i < n - 1; i++) {
            if (s.charAt(i) == '1') {
                cnt += 1;
                s.append(two ? '2' : '1');
            } else {
                s.append(two ? "22" : "11");
            }
            two = !two;
        }
        return (n != 1) ? cnt : 1;
    }
}
