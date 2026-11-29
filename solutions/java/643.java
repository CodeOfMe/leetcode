// 643. Maximum Average Subarray I
import java.util.*;

class Solution {
    // 定长滑动窗口：维护窗口和，求最大均值
    public double findMaxAverage(int[] nums, int k) {
        long windowSum = 0;
        for (int i = 0; i < k; i++) windowSum += nums[i];
        double maxAvg = (double) windowSum / k;
        int j = 0;
        for (int i = k; i < nums.length; i++) {
            windowSum += nums[i];
            windowSum -= nums[j];
            maxAvg = Math.max(maxAvg, (double) windowSum / k);
            j++;
        }
        return maxAvg;
    }
}
