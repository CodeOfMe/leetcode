// 41. First Missing Positive
import java.util.*;
class Solution {
    public int firstMissingPositive(int[] nums) {
        // 排序后从小到大扫描，res 记录当前缺失的最小正整数
        int[] s = nums.clone();
        Arrays.sort(s);
        int res = 1;
        for (int num : s) {
            if (num == res) res += 1;
        }
        return res;
    }
}
