// 1190. Reverse Substrings Between Each Pair of Parentheses
import java.util.*;
class Solution {
    // 用栈保存每层字符串片段；遇 ')' 弹出当前层翻转后拼回上一层
    public String reverseParentheses(String s) {
        Deque<StringBuilder> stack = new ArrayDeque<>();
        stack.push(new StringBuilder()); // 初始化栈，存当前层片段
        for (char c : s.toCharArray()) {
            if (c == '(') {
                stack.push(new StringBuilder()); // 新的空层
            } else if (c == ')') {
                StringBuilder add = stack.pop();
                add.reverse();                 // 翻转栈顶
                stack.peek().append(add);      // 拼回上一层
            } else {
                stack.peek().append(c);        // 普通字符追加到当前层
            }
        }
        return stack.pop().toString();
    }
}
