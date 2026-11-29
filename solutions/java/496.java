// 496. Next Greater Element I
import java.util.*;
class Solution {
    public int[] nextGreaterElement(int[] nums1, int[] nums2) {
        // 对 nums1 每个元素在 nums2 中定位后向右找第一个更大者，找不到记 -1。
        Map<Integer, Integer> pos = new HashMap<>();
        for (int i = 0; i < nums2.length; i++) pos.put(nums2[i], i);
        int[] out = new int[nums1.length];
        for (int i = 0; i < nums1.length; i++) {
            int num = nums1[i];
            out[i] = -1;
            int p = pos.get(num);
            for (int j = p + 1; j < nums2.length; j++) {
                if (nums2[j] > num) { out[i] = nums2[j]; break; }
            }
        }
        return out;
    }
}
