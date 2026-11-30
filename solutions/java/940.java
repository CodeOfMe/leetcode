// 940. Distinct Subsequences II
import java.util.*;
class Solution {
    public int distinctSubseqII(String s) {
        final long MOD = 1000000007L;
        long res = 0;
        Map<Character, Long> end = new HashMap<>();  // 每个字符上次出现时的结果
        for (char c : s.toCharArray()) {
            long e = end.getOrDefault(c, 0L);
            long newRes = ((res * 2 + 1 - e) % MOD + MOD) % MOD;  // 非负取模
            long newEnd = res + 1;
            res = newRes;
            end.put(c, newEnd);
        }
        return (int)(res % MOD);
    }
}
