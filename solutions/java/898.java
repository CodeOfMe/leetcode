// 898. Bitwise ORs of Subarrays
import java.util.*;
class Solution {
    public int subarrayBitwiseORs(int[] A) {
        Set<Integer> nums = new HashSet<>();     // 所有子数组 OR 的去重集合
        Set<Integer> pre = new HashSet<>();       // 以“上一个元素”结尾的 OR 值集合
        for (int a : A) {
            Set<Integer> cur = new HashSet<>();   // {a} | {num | a}
            cur.add(a);
            for (int num : pre) cur.add(num | a);
            nums.addAll(cur);                     // nums |= cur
            pre = cur;
        }
        return nums.size();
    }
}
