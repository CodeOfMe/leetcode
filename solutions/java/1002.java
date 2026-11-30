// 1002. Find Common Characters
import java.util.*;

class Solution {
    public List<String> commonChars(String[] A) {
        // minCnt[k] = 该字母在所有字符串中的最小出现次数；seenCnt[k] = 出现该字母的字符串数量
        int[] minCnt = new int[26];
        int[] seenCnt = new int[26];
        Arrays.fill(minCnt, Integer.MAX_VALUE);

        for (String w : A) {
            int[] freq = new int[26];
            for (char ch : w.toCharArray()) freq[ch - 'a']++;
            for (int k = 0; k < 26; k++) {
                if (freq[k] > 0) {
                    minCnt[k] = Math.min(minCnt[k], freq[k]); // 更新最小出现次数
                    seenCnt[k] += 1;                          // 记录出现过的字符串数
                }
            }
        }

        List<String> res = new ArrayList<>();
        if (A.length > 0) {
            for (int k = 0; k < 26; k++) {
                if (seenCnt[k] == A.length) {
                    // 只出现在所有字符串中的字母，按最小频次加入结果
                    for (int t = 0; t < minCnt[k]; t++) res.add(String.valueOf((char) ('a' + k)));
                }
            }
        }
        return res;
    }
}
