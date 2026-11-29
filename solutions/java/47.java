// 47. Permutations II
import java.util.*;
class Solution {
    // Python 版用集合去重生成全部不重复排列。这里先排序，再在回溯时对同一层重复值剪枝。
    public List<List<Integer>> permuteUnique(int[] nums) {
        Arrays.sort(nums);
        List<List<Integer>> res = new ArrayList<>();
        backtrack(res, new ArrayList<>(), new boolean[nums.length], nums);
        return res;
    }

    private void backtrack(List<List<Integer>> res, List<Integer> path, boolean[] used, int[] nums) {
        if (path.size() == nums.length) {
            res.add(new ArrayList<>(path));
            return;
        }
        for (int i = 0; i < nums.length; i++) {
            if (used[i]) continue;
            // 跳过同一层重复值与前一个未被使用的相同值
            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;
            used[i] = true;
            path.add(nums[i]);
            backtrack(res, path, used, nums);
            path.remove(path.size() - 1);
            used[i] = false;
        }
    }
}
