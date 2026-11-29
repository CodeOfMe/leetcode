// 763. Partition Labels
import java.util.*;
class Solution {
    // 忠实还原 Python 思路：每次找最小的 i，使前缀 S[:i] 的字符集与剩余 S[i:] 的字符集无交集。
    public List<Integer> partitionLabels(String S) {
        List<Integer> sizes = new ArrayList<>();
        int n = S.length(), start = 0;
        while (start < n) {
            int i = 1;
            while (true) {
                boolean[] seen = new boolean[26];
                boolean overlap = false;
                for (int k = start; k < start + i; k++) seen[S.charAt(k) - 'a'] = true;
                for (int k = start + i; k < n; k++) {
                    if (seen[S.charAt(k) - 'a']) { overlap = true; break; }
                }
                if (!overlap) break;
                i++;
            }
            sizes.add(i);
            start += i;
        }
        return sizes;
    }
}
