// 137. Single Number II
import java.util.*;
class Solution {
    // 数学法：(去重和 * 3 - 原和) / 2。结果恒为偶数，整除与 Python // 一致。
    public int singleNumber(int[] nums) {
        Set<Integer> set = new HashSet<>();
        long sumSet = 0, sumAll = 0;
        for (int v : nums) {
            sumAll += v;
            if (set.add(v)) sumSet += v;
        }
        return (int) ((sumSet * 3 - sumAll) / 2);
    }
}
