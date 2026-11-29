// 1081. Smallest Subsequence of Distinct Characters
import java.util.*;
class Solution {
    // 寻找字符串 S 的最短子序列，使其包含 S 中每个不同字符恰好一次（字典序最小）。
    public String smallestSubsequence(String S) {
        // last[c] 记录每个字符最后出现的位置
        Map<Character, Integer> last = new HashMap<>();
        for (int i = 0; i < S.length(); i++) last.put(S.charAt(i), i);

        StringBuilder res = new StringBuilder(); // 结果字符串
        int left = 0; // 左指针

        while (!last.isEmpty()) { // 当 last 不为空时继续循环
            // 找到 last 中最小的索引值
            int right = Integer.MAX_VALUE;
            for (int v : last.values()) right = Math.min(right, v);

            // 在左区间 [left, right] 内寻找最左侧且不在结果字符串中的最小字符及其索引
            char bestC = 0; int bestI = -1;
            for (int i = left; i <= right; i++) {
                if (!last.containsKey(S.charAt(i))) continue; // 已选入结果（从 last 中删除）
                if (bestI == -1 || S.charAt(i) < S.charAt(bestI)) {
                    bestC = S.charAt(i); bestI = i;
                }
            }

            left = bestI + 1;          // 更新左指针为当前字符的下一个位置
            res.append(bestC);         // 将找到的字符添加到结果
            last.remove(bestC);        // 从 last 中删除该字符以防止重复使用
        }
        return res.toString();
    }
}
