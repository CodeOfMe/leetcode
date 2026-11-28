// 42. Trapping Rain Water
import java.util.*;
class Solution {
    public int trap(int[] height) {
        // 先用 left 记录每个位置左侧最高墙的高度，再反向遍历统计储水量
        int n = height.length;
        int[] left = new int[n];
        int res = 0, l = 0;
        for (int i = 0; i < n; i++) { left[i] = l; if (height[i] > l) l = height[i]; }
        int r = 0;
        for (int i = n - 1; i >= 0; i--) {
            int roof = Math.min(left[i], r);
            if (roof > height[i]) res += roof - height[i];
            if (height[i] > r) r = height[i];
        }
        return res;
    }
}
