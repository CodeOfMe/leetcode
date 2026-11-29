// 503. Next Greater Element II
import java.util.*;
class Solution {
    public int[] nextGreaterElements(int[] nums) {
        // 单调栈 + 遍历两次数组处理环形。stack 存索引，res 初始化为 -1。
        int n = nums.length;
        int[] res = new int[n];
        Arrays.fill(res, -1);
        Deque<Integer> stack = new ArrayDeque<>();
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < n; i++) {
                while (!stack.isEmpty() && nums[stack.peek()] < nums[i]) {
                    res[stack.pop()] = nums[i];
                }
                if (j == 1 && stack.isEmpty()) break;
                stack.push(i);
            }
        }
        return res;
    }
}
