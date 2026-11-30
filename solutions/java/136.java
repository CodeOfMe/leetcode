// 136. Single Number
import java.util.*;
class Solution {
    // 用 HashSet 做 toggle：没有则加入，再次出现则删除，最后剩下的就是只出现一次的数
    public int singleNumber(int[] nums) {
        Set<Integer> countSet = new HashSet<>();
        for (int num : nums) {
            if (!countSet.contains(num))
                countSet.add(num);
            else
                countSet.remove(num);
        }
        return countSet.iterator().next();
    }
}
