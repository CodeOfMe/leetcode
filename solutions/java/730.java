// 730. Count Different Palindromic Subsequences
import java.util.*;
class Solution {
    int mod = (int) (1e9 + 7);
    String S;
    Map<Long, Integer> memo = new HashMap<>();

    public int countPalindromicSubsequences(String S) {
        // 设置模数和缓存字典以避免重复计算
        this.S = S;
        // 从整个字符串的两端开始递归计算回文子序列数
        return dfs(0, S.length() - 1);
    }

    private int dfs(int i, int j) {
        long key = (long) i * 100000 + j;
        // 如果子问题已经解决过，则直接返回结果
        if (memo.containsKey(key)) {
            return memo.get(key);
        }

        int cnt = 0;
        // 遍历'a', 'b', 'c', 'd'四个字符，尝试找到它们在当前子串中的位置
        for (char ch = 'a'; ch <= 'd'; ch++) {
            int l = S.indexOf(ch, i);
            if (l < 0 || l > j) continue; // 没有找到对应字符时跳过
            int r = S.lastIndexOf(ch);
            if (r < i) continue;

            // 如果左右边界不同，说明有内部子序列，则递归计算中间部分的回文数并加2（包含边界）
            if (l != r) {
                cnt += dfs(l + 1, r - 1) + 2;
            } else {
                // 如果左右边界相同，直接计数+1
                cnt += 1;
            }
            cnt %= mod;
        }

        memo.put(key, cnt % mod);
        return memo.get(key);
    }
}
