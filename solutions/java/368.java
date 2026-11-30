// 368. Largest Divisible Subset
import java.util.*;
class Solution {
    // dp[i] 保存以 nums[i] 结尾的最大可整除子集（nums 已升序排序）。
    // 双重循环枚举 i<j，若 dp[j] 末尾能被 dp[i] 末尾整除且 dp[i] 更长，则接上 dp[j] 末尾。
    public List<Integer> largestDivisibleSubset(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        List<List<Integer>> dp = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            List<Integer> single = new ArrayList<>();
            single.add(nums[i]);
            dp.add(single);
        }

        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                int lastJ = dp.get(j).get(dp.get(j).size() - 1);
                int lastI = dp.get(i).get(dp.get(i).size() - 1);
                if (lastJ % lastI == 0 && dp.get(i).size() >= dp.get(j).size()) {
                    List<Integer> nxt = new ArrayList<>(dp.get(i));
                    nxt.add(lastJ);
                    dp.set(j, nxt);
                }
            }
        }

        if (dp.isEmpty()) return new ArrayList<>();
        // 取最长的子集（Python 用稳定排序按长度取最后一个）
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (dp.get(i).size() > dp.get(best).size()) best = i;
        }
        return dp.get(best);
    }
}
