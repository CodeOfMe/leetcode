// 1248. Count Number of Nice Subarrays
import java.util.*;
class Solution {
    // 奇数下标列表加哨兵 -1 与 n；对每个恰含 k 个奇数的窗口累加左右可选数之积
    public int numberOfSubarrays(int[] nums, int k) {
        int n = nums.length;
        List<Integer> odds = new ArrayList<>();
        odds.add(-1);
        for (int i = 0; i < n; i++) if (nums[i] % 2 == 1) odds.add(i);
        odds.add(n);
        int ans = 0;
        for (int j = k; j < odds.size() - 1; j++)
            ans += (odds.get(j - k + 1) - odds.get(j - k)) * (odds.get(j + 1) - odds.get(j));
        return ans;
    }
}
