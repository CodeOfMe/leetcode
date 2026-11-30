// 442. Find All Duplicates in an Array
import java.util.*;
class Solution {
    // 寻找数组中重复的元素：利用原地取反标记。
    // 对每个 nums[i]，看 abs(nums[i])-1 位置：若该位置数值 < 0 表示之前已访问过，加入结果；
    // 否则把该位置取反，标记为已访问。
    public List<Integer> findDuplicates(int[] nums) {
        List<Integer> out = new ArrayList<>();
        for (int i = 0; i < nums.length; i++) {
            int v = Math.abs(nums[i]);
            if (nums[v - 1] < 0) {
                out.add(v);            // 之前已访问过，加入结果
            } else {
                nums[v - 1] *= -1;     // 取反标记为已访问
            }
        }
        return out;
    }
}
