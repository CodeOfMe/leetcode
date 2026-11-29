// 26. Remove Duplicates from Sorted Array
import java.util.*;
class Solution {
    public int removeDuplicates(int[] nums) {
        // 逆向遍历，删除相邻相等的元素，返回删除的元素个数（与原 Python 语义一致）
        int n = nums.length;
        List<Integer> list = new ArrayList<>();
        for (int v : nums) list.add(v);
        // 从倒数第二个元素开始向前检查相邻两个元素是否相等，相等则删除该元素
        for (int i = n - 1; i >= 1; i--) {
            if (i < list.size() && list.get(i) == list.get(i - 1)) {
                list.remove(i); // 删除索引 i 处的元素
            }
        }
        for (int i = 0; i < list.size(); i++) nums[i] = list.get(i); // 写回原数组
        return n - list.size(); // 返回删除的元素个数
    }
}
