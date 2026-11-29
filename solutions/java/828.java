// 828. Count Unique Characters of All Substrings of a Given String
import java.util.*;
class Solution {
    public int uniqueLetterString(String S) {
        // 每个大写字母记录最近两次出现位置 (k, j)，初始化为 -1
        int[] k = new int[26], j = new int[26];
        Arrays.fill(k, -1);
        Arrays.fill(j, -1);
        long res = 0;
        int n = S.length();
        for (int i = 0; i < n; i++) {
            int c = S.charAt(i) - 'A';
            // 当前字符对结果的全部贡献
            res += (long)(i - j[c]) * (j[c] - k[c]);
            k[c] = j[c];
            j[c] = i;
        }
        // 收尾：把每个字母最后一次出现延伸到串尾
        for (int c = 0; c < 26; c++)
            res += (long)(n - j[c]) * (j[c] - k[c]);
        return (int)(res % 1000000007L);
    }
}
