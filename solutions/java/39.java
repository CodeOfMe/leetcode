// 39. Combination Sum
import java.util.*;
class Solution {
    public List<List<Integer>> combinationSum(int[] candidates, int target) {
        // 迭代栈：每个状态记录 (当前和, 当前组合, 起始下标)，忠实还原 Python 的栈解法
        List<List<Integer>> result = new ArrayList<>();
        int n = candidates.length;
        Deque<Integer> sums = new ArrayDeque<>();
        Deque<List<Integer>> paths = new ArrayDeque<>();
        Deque<Integer> rights = new ArrayDeque<>();
        sums.push(0);
        paths.push(new ArrayList<>());
        rights.push(0);

        while (!sums.isEmpty()) {
            int sum = sums.pop();
            List<Integer> path = paths.pop();
            int right = rights.pop();

            for (int i = right; i < n; i++) {
                if (sum + candidates[i] < target) {
                    List<Integer> np = new ArrayList<>(path);
                    np.add(candidates[i]);
                    sums.push(sum + candidates[i]);
                    paths.push(np);
                    rights.push(i);
                } else if (sum + candidates[i] == target) {
                    List<Integer> sol = new ArrayList<>(path);
                    sol.add(candidates[i]);
                    result.add(sol);
                }
            }
        }
        return result;
    }
}
