// 456. 132 Pattern
import java.util.*;
class Solution {
    // 逆序遍历，单调栈维护 s3（被弹出的最大值），当前元素小于 s3 即找到 132 模式
    public boolean find132pattern(int[] nums) {
        Deque<Integer> stack = new ArrayDeque<>();
        long s3 = Long.MIN_VALUE;
        for (int i = nums.length - 1; i >= 0; i--) {
            long x = nums[i];
            if (x < s3) return true;
            while (!stack.isEmpty() && stack.peekLast() < nums[i]) s3 = stack.pollLast();
            stack.addLast(nums[i]);
        }
        return false;
    }
}
