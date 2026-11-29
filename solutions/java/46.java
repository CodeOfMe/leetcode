// 46. Permutations
import java.util.*;
class Solution {
    // Python 版直接用 itertools.permutations。这里用标准回溯法生成全部排列。
    public List<List<Integer>> permute(int[] nums) {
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
            if (!used[i]) {
                used[i] = true;
                path.add(nums[i]);
                backtrack(res, path, used, nums);
                path.remove(path.size() - 1);
                used[i] = false;
            }
        }
    }
}
