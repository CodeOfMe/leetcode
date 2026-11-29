// 32. Longest Valid Parentheses
import java.util.*;
class Solution {
    // 栈存索引：右括号匹配成功则出栈，否则入栈当前索引；最后加哨兵算相邻间隔
    public int longestValidParentheses(String s) {
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == ')' && !stack.isEmpty() && s.charAt(stack.peekLast()) == '(') {
                stack.pollLast(); // 匹配成功，出栈
            } else {
                stack.addLast(i); // 入栈当前索引或左括号
            }
        }

        // 在栈中添加哨兵 -1 和字符串长度，方便计算间隔
        List<Integer> full = new ArrayList<>();
        full.add(-1);
        full.addAll(stack);
        full.add(s.length());

        int mx = 0;
        for (int i = 0; i + 1 < full.size(); i++)
            mx = Math.max(mx, full.get(i + 1) - full.get(i) - 1);

        return full.size() > 2 ? mx : s.length();
    }
}
