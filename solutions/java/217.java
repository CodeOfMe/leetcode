// 217. Contains Duplicate
import java.util.*;
class Solution {
    // 用哈希集合模拟 Python 的 dict 判重
    public boolean containsDuplicate(int[] nums) {
        Set<Integer> seen = new HashSet<>();
        for (int x : nums) {
            if (!seen.add(x)) return true;
        }
        return false;
    }
}
