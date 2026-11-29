// 473. Matchsticks to Square
import java.util.*;
class Solution {
    int[] nums;
    int l;
    boolean[] used;

    // DFS：index 当前下标，edge 当前边剩余，count 还需完成的边数
    boolean dfs(int index, int edge, int count) {
        for (int i = index; i < nums.length; i++) {
            if (used[i] || edge - nums[i] < 0) {
                continue;
            }
            used[i] = true; // 对应 Python 的 used | {i}
            boolean ok = false;
            if (edge - nums[i] > 0 && dfs(i + 1, edge - nums[i], count)) {
                ok = true;
            } else if ((edge - nums[i] == 0 && (count != 0 && dfs(1, l, count - 1))) || count == 0) {
                // 还原 Python 优先级：(A and B) or (not count)
                ok = true;
            }
            if (ok) return true;
            used[i] = false; // 回溯
        }
        return false;
    }

    public boolean makesquare(int[] nums) {
        int sm = 0;
        for (int v : nums) sm += v;
        if (nums.length < 4 || sm % 4 != 0) return false;
        l = sm / 4;
        // 降序排序，便于剪枝
        Integer[] arr = new Integer[nums.length];
        for (int i = 0; i < nums.length; i++) arr[i] = nums[i];
        Arrays.sort(arr, Collections.reverseOrder());
        this.nums = new int[arr.length];
        for (int i = 0; i < arr.length; i++) this.nums[i] = arr[i];
        if (this.nums[0] > l) return false;
        used = new boolean[nums.length];
        used[0] = true;
        boolean a = (this.nums[0] == l) && dfs(1, l, 1);
        return a || dfs(1, l - this.nums[0], 2);
    }
}
