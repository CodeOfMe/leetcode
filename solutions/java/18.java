// 18. 4Sum
import java.util.*;
class Solution {
    public List<List<Integer>> fourSum(int[] nums, int target) {
        List<List<Integer>> res = new ArrayList<>();
        Set<List<Integer>> resSet = new HashSet<>();
        Arrays.sort(nums);
        int n = nums.length;
        for (int i = 0; i < n - 1; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
            for (int j = i + 1; j < n; j++) {
                int l = j + 1, r = n - 1;
                while (l < r) {
                    long sm = (long) nums[i] + nums[j] + nums[l] + nums[r];
                    if (sm < target) l++;
                    else if (sm > target) r--;
                    else {
                        List<Integer> t = Arrays.asList(nums[i], nums[j], nums[l], nums[r]);
                        if (!resSet.contains(t)) {
                            resSet.add(t);
                            res.add(new ArrayList<>(t));
                        }
                        l++; r--;
                    }
                }
            }
        }
        return res;
    }
}
