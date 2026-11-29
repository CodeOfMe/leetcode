// 798. Smallest Rotation with Highest Score
import java.util.*;
class Solution {
    public int bestRotation(int[] nums) {
        int N = nums.length;
        int[] change = new int[N];
        Arrays.fill(change, 1);
        for (int i = 0; i < N; i++) {
            // Java 的 % 可能为负，需要修正为非负下标
            int idx = (i - nums[i] + 1) % N;
            if (idx < 0) idx += N;
            change[idx] -= 1;
        }
        // 前缀和累加得到每个旋转的得分
        for (int i = 1; i < N; i++) change[i] += change[i - 1];
        int best = 0;
        for (int i = 1; i < N; i++) if (change[i] > change[best]) best = i;
        return best;
    }
}
