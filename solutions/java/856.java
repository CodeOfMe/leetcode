// 856. Score of Parentheses
import java.util.*;

class Solution {
    // 栈解法：遇左括号压 0，遇右括号弹栈计算子式分数
    public int scoreOfParentheses(String s) {
        Deque<Integer> stack = new ArrayDeque<>();
        int res = 0;
        for (char c : s.toCharArray()) {
            if (c == '(') {
                stack.push(0);   // 对应其右括号的分值先设 0
            } else {
                // add = 2 * pop or 1（pop 为 0 时取 1）
                int add = 2 * stack.pop();
                if (add == 0) add = 1;
                if (!stack.isEmpty()) {
                    stack.push(stack.pop() + add);
                } else {
                    res += add;
                }
            }
        }
        return res;
    }
}
