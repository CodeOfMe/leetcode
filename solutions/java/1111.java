// 1111. Maximum Nesting Depth of Two Valid Parentheses Strings
import java.util.*;
class Solution {
    public int[] maxDepthAfterSplit(String seq) {
        Deque<Integer> stack = new ArrayDeque<>(); // 用正负号交替标记左括号索引
        int[] res = new int[seq.length()];
        for (int i = 0; i < seq.length(); i++) {
            char c = seq.charAt(i);
            if (c == '(') {
                // 栈空或栈顶为负(已分配给 B) 时用正索引(A 组)，否则用负索引(B 组)
                if (stack.isEmpty() || stack.peek() < 0) stack.push(i);
                else stack.push(-i);
            } else {
                int ind = stack.pop();
                // 配对的左括号若为正索引，说明本层是嵌套奇数层，分配给 B(1)
                if (ind >= 0) {
                    res[i] = res[ind] = 1;
                }
            }
        }
        return res;
    }
}
