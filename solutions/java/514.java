// 514. Freedom Trail
import java.util.*;
class Solution {
    // 旋转环与键的最小步骤问题。
    // indexDict 记录字符在环中的所有位置；dp[i] 记录到达环上位置 i 的最小步骤数。
    // 环上两位置 i,j 的距离取顺时针/逆时针的较小者。
    public int findRotateSteps(String ring, String key) {
        int n = ring.length();
        Map<Character, List<Integer>> indexDict = new HashMap<>();
        for (int i = 0; i < n; i++)
            indexDict.computeIfAbsent(ring.charAt(i), x -> new ArrayList<>()).add(i);

        int[] dp = new int[n];
        // 初始化：key 首字符在环中所有位置，初始步数为最小旋转 +1（按下按钮）
        for (int i : indexDict.get(key.charAt(0)))
            dp[i] = Math.min(i, n - i) + 1;

        // 遍历 key 的其余字符，更新 dp
        for (int k = 1; k < key.length(); k++) {
            char c = key.charAt(k);
            char pre = c;   // 忠实还原 Python：pre = c，源位置集合与目标相同
            for (int i : indexDict.get(c)) {
                int best = Integer.MAX_VALUE;
                for (int j : indexDict.get(pre)) {
                    int dist = (i >= j) ? Math.min(i - j, n + j - i)
                                        : Math.min(j - i, n + i - j);
                    best = Math.min(best, dp[j] + dist);
                }
                dp[i] = best + 1;
            }
        }

        // 结果：key 末字符对应位置的最小 dp
        int res = Integer.MAX_VALUE;
        for (int i : indexDict.get(key.charAt(key.length() - 1)))
            res = Math.min(res, dp[i]);
        return res;
    }
}
