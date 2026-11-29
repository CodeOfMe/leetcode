// 1092. Shortest Common Supersequence
#include "common.h"
class Solution {
public:
    // 计算两个字符串的最长公共子序列(LCS)。用长度 DP + 回溯重建，
    // 保持与 Python 相同的算法与并列取舍（字符不同时取较长者，等长时优先取 dp[i-1][j]）。
    string compute_lcs(const string& s, const string& t) {
        int m = s.size(), n = t.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++)
                if (s[i - 1] != t[j - 1])
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                else
                    dp[i][j] = dp[i - 1][j - 1] + 1;

        // 回溯重建 LCS 字符串
        string lcs;
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (s[i - 1] == t[j - 1]) { lcs.push_back(s[i - 1]); i--; j--; }
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--; // 等长时优先上移
            else j--;
        }
        reverse(lcs.begin(), lcs.end());
        return lcs;
    }

    // 返回 str1 与 str2 的最短公共超序列
    string shortestCommonSupersequence(string str1, string str2) {
        string lcs = compute_lcs(str1, str2);
        string ans;
        int i = 0, j = 0;
        int m = str1.size(), n = str2.size();

        // 遍历 LCS 中的每个字符 ch
        for (char ch : lcs) {
            while (i < m && str1[i] != ch) ans += str1[i++];
            while (j < n && str2[j] != ch) ans += str2[j++];
            // 添加当前字符 ch，并更新指针 i 和 j
            ans += ch;
            i++; j++;
        }
        // 追加剩余部分 str1[i:] 与 str2[j:]
        ans += str1.substr(i);
        ans += str2.substr(j);
        return ans;
    }
};
