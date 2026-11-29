// 686. Repeated String Match
import java.util.*;
class Solution {
    public int repeatedStringMatch(String A, String B) {
        int la = A.length(), lb = B.length();
        // 从 1 到 lb/la+2，检查 B 是否是 A 重复 i 次的子串
        int maxCnt = 2 + lb / la;
        for (int i = 1; i <= maxCnt; i++) {
            StringBuilder sb = new StringBuilder();
            for (int k = 0; k < i; k++) sb.append(A);
            if (sb.toString().contains(B)) return i;
        }
        return -1;
    }
}
