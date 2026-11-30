// 97. Interleaving String
import java.util.*;

class Solution {
    private String s1, s2, s3;
    private int l1, l2, l3;
    private int[][] memo; // 0 未计算，1 true，-1 false

    // 记忆化搜索，判断 s1[i..] 与 s2[j..] 能否交错形成 s3[k..]
    private boolean dfs(int i, int j, int k) {
        if (memo[i][j] != 0) return memo[i][j] == 1;
        boolean ans = k >= l3 // s3 的当前字符匹配结束情况
                || (i < l1 && s3.charAt(k) == s1.charAt(i) && dfs(i + 1, j, k + 1)) // 尝试从 s1 取字符
                || (j < l2 && s3.charAt(k) == s2.charAt(j) && dfs(i, j + 1, k + 1)); // 尝试从 s2 取字符
        memo[i][j] = ans ? 1 : -1;
        return ans;
    }

    // 判断字符串 s1 和 s2 是否可以交错形成 s3
    public boolean isInterleave(String s1, String s2, String s3) {
        this.s1 = s1;
        this.s2 = s2;
        this.s3 = s3;
        l1 = s1.length();
        l2 = s2.length();
        l3 = s3.length();

        if (l3 != l1 + l2) return false; // 初步验证 s3 的长度是否合理

        memo = new int[l1 + 1][l2 + 1];
        return dfs(0, 0, 0); // 从起点开始查找交错路径
    }
}
