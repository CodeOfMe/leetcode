// 645. Set Mismatch
import java.util.*;

class Solution {
    // 统计次数：出现 2 次的是重复值，1..n 中次数为 0 的是缺失值
    public int[] findErrorNums(int[] nums) {
        int[] cnt = new int[nums.length + 1];
        for (int v : nums) cnt[v]++;
        int dup = -1, miss = -1;
        for (int i = 1; i <= nums.length; i++) {
            if (cnt[i] == 2) dup = i;
            if (cnt[i] == 0) miss = i;
        }
        return new int[]{dup, miss};
    }
}
