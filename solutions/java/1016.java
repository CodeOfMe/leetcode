// 1016. Binary String With Substrings Representing 1 To N
import java.util.*;
class Solution {
    // 收集 S 所有子串的二进制值（落在 [1,N] 内），再检查 1..N 是否全部出现。
    // 子串值随延长单调增，超过 N 即停止，与 Python 的集合差集思路等价。
    public boolean queryString(String S, int N) {
        int L = S.length();
        Set<Integer> seen = new HashSet<>();
        for (int i = 0; i < L; i++) {
            int v = 0;
            for (int j = i; j < L; j++) {
                v = v * 2 + (S.charAt(j) - '0');
                if (v > N) break;
                if (v >= 1) seen.add(v);
            }
        }
        for (int t = 1; t <= N; t++) {
            if (!seen.contains(t)) return false;
        }
        return true;
    }
}
