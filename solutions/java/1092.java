// 1092. Shortest Common Supersequence
import java.util.*;
class Solution {
    // 计算两个字符串的最长公共子序列(LCS)。用长度 DP + 回溯重建，
    // 保持与 Python 相同的算法与并列取舍（字符不同时取较长者，等长时优先取 dp[i-1][j]）。
    String computeLCS(String s, String t) {
        int m = s.length(), n = t.length();
        int[][] dp = new int[m + 1][n + 1];
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (s.charAt(i - 1) != t.charAt(j - 1))
                    dp[i][j] = Math.max(dp[i - 1][j], dp[i][j - 1]);
                else
                    dp[i][j] = dp[i - 1][j - 1] + 1;

        // 回溯重建 LCS 字符串
        StringBuilder lcs = new StringBuilder();
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (s.charAt(i - 1) == t.charAt(j - 1)) { lcs.append(s.charAt(i - 1)); i--; j--; }
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--; // 等长时优先上移
            else j--;
        }
        return lcs.reverse().toString();
    }

    // 返回 str1 与 str2 的最短公共超序列
    public String shortestCommonSupersequence(String str1, String str2) {
        String lcs = computeLCS(str1, str2);
        StringBuilder ans = new StringBuilder();
        int i = 0, j = 0;
        int m = str1.length(), n = str2.length();

        // 遍历 LCS 中的每个字符 ch
        for (int k = 0; k < lcs.length(); k++) {
            char ch = lcs.charAt(k);
            while (i < m && str1.charAt(i) != ch) ans.append(str1.charAt(i++));
            while (j < n && str2.charAt(j) != ch) ans.append(str2.charAt(j++));
            // 添加当前字符 ch，并更新指针 i 和 j
            ans.append(ch);
            i++; j++;
        }
        // 追加剩余部分 str1[i:] 与 str2[j:]
        ans.append(str1.substring(i));
        ans.append(str2.substring(j));
        return ans.toString();
    }
}
