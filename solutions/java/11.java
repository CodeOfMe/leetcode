// 11. Container With Most Water
import java.util.*;
class Solution {
    public int maxArea(int[] height) {
        int left = 0, right = height.length - 1, mx = 0;
        while (left < right) {
            mx = Math.max(mx, (right - left) * Math.min(height[left], height[right]));
            if (height[left] < height[right]) left++;
            else right--;
        }
        return mx;
    }
}
