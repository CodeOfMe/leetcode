// 740. Delete and Earn
import java.util.*;
class Solution {
    public int deleteAndEarn(int[] nums) {
        // 统计每个数字的出现次数，初始化动态规划字典 dp 和最大值字典 maxs
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int v : nums) cnt.put(v, cnt.getOrDefault(v, 0) + 1);

        // 对 nums 去重并排序
        TreeSet<Integer> set = new TreeSet<>();
        for (int v : nums) set.add(v);
        List<Integer> uniq = new ArrayList<>(set);
        int n = uniq.size();

        if (n < 2) {
            // 如果数字少于两个，直接返回第一个数的累积值
            return n == 0 ? 0 : uniq.get(0) * cnt.get(uniq.get(0));
        }

        int[] dp = new int[n];
        int[] maxs = new int[n];

        for (int i = 0; i < n; i++) {
            dp[i] = uniq.get(i) * cnt.get(uniq.get(i)); // 计算当前数字累积值并存入dp

            if (i >= 2) {
                if (uniq.get(i - 1) < uniq.get(i) - 1) { // 检查是否可以累加
                    dp[i] += maxs[i - 1];
                } else {
                    dp[i] += maxs[i - 2];
                }
                maxs[i] = Math.max(dp[i], maxs[i - 1]); // 更新最大值字典
            } else if (i >= 1) {
                if (uniq.get(i - 1) < uniq.get(i) - 1) { // 检查是否可以累加
                    dp[i] += dp[i - 1];
                }
                maxs[i] = Math.max(dp[i], dp[i - 1]); // 更新最大值字典
            } else {
                maxs[i] = dp[i]; // 初始化第一个位置的最大值
            }
        }

        return Math.max(dp[n - 1], dp[n - 2]); // 返回最后两个累积值中的较大者
    }
}
