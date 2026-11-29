// 753. Cracking the Safe
import java.util.*;
class Solution {
    public String crackSafe(int n, int k) {
        // 贪心构造 de Bruijn 序列：s 初始为 n-1 个 '0'，D 为 '9876543210' 的最后 k 个字符。
        // 迭代 k^n 次，每次选 D 中第一个使新后缀 (s+d)[-n:] 尚未出现在 s 中的数字 d 追加。
        int total = 1;
        for (int i = 0; i < n; i++) total *= k; // k^n
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < n - 1; i++) sb.append('0');
        String s = sb.toString();
        String D = "9876543210".substring(10 - k); // 最后 k 个字符

        for (int iter = 0; iter < total; iter++) {
            char chosen = '0';
            String tail = s.substring(s.length() - (n - 1)); // s 的最后 n-1 个字符
            for (int i = 0; i < D.length(); i++) {
                char d = D.charAt(i);
                String cand = tail + d; // 候选后缀 (s+d)[-n:]
                if (!s.contains(cand)) { chosen = d; break; }
            }
            s += chosen;
        }
        return s;
    }
}
