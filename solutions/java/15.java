// 15. 3Sum
import java.util.*;
class Solution {
    public List<List<Integer>> threeSum(int[] nums) {
        List<List<Integer>> res = new ArrayList<>();
        Set<List<Integer>> resSet = new HashSet<>();
        Arrays.sort(nums);
        int n = nums.length;
        for (int i = 0; i + 2 < n; i++) {
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sm = nums[i] + nums[l] + nums[r];
                if (sm < 0) l++;
                else if (sm > 0) r--;
                else {
                    List<Integer> t = Arrays.asList(nums[i], nums[l], nums[r]);
                    if (!resSet.contains(t)) {
                        resSet.add(t);
                        res.add(new ArrayList<>(t));
                    }
                    l++; r--;
                }
            }
        }
        return res;
    }
}
