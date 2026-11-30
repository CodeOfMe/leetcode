// 40. Combination Sum II
import java.util.*;
class Solution {
    public List<List<Integer>> combinationSum2(int[] candidates, int target) {
        List<List<Integer>> res = new ArrayList<>();
        int[] sorted = candidates.clone();
        Arrays.sort(sorted);
        dfs(sorted, target, 0, new ArrayList<>(), res);
        return res;
    }

    // 忠实还原 Python 的 dfs：每次从候选列表里移除选中的元素再递归，
    // 用 path 去重保证组合唯一，i>1 且相邻相等时跳过。
    private void dfs(int[] nums, int target, int index, List<Integer> path, List<List<Integer>> res) {
        if (target < 0) return;
        if (target == 0) {
            if (!pathInRes(res, path)) res.add(new ArrayList<>(path));
            return;
        }
        for (int i = index; i < nums.length; i++) {
            if (i > 1 && nums[i] == nums[i - 1]) continue;
            // 构造 nums[:i] + nums[i+1:]（移除下标 i 的元素）
            int[] sub = new int[nums.length - 1];
            int p = 0;
            for (int k = 0; k < nums.length; k++) if (k != i) sub[p++] = nums[k];
            List<Integer> npath = new ArrayList<>(path);
            npath.add(nums[i]);
            dfs(sub, target - nums[i], i, npath, res);
        }
    }

    private boolean pathInRes(List<List<Integer>> res, List<Integer> path) {
        for (List<Integer> r : res) if (r.equals(path)) return true;
        return false;
    }
}
