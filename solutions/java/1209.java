// 1209. Remove All Adjacent Duplicates in String II
import java.util.*;
class Solution {
    // 栈记录 (字符, 连续次数)；达到 k 次则弹出
    public String removeDuplicates(String s, int k) {
        Deque<int[]> stack = new ArrayDeque<>(); // {字符, 计数}
        for (int idx = 0; idx < s.length(); idx++) {
            char c = s.charAt(idx);
            if (stack.isEmpty() || stack.peek()[0] != c)
                stack.push(new int[]{c, 1});
            else
                stack.peek()[1]++;
            if (!stack.isEmpty() && stack.peek()[1] == k)
                stack.pop(); // 达到 k 次，弹出
        }
        StringBuilder res = new StringBuilder();
        // 栈是后进先出，需从底向上拼接
        for (int[] it : stack)
            for (int j = 0; j < it[1]; j++)
                res.append((char) it[0]);
        return res.reverse().toString();
    }
}
