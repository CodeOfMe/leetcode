// 20. Valid Parentheses
import java.util.*;
class Solution {
    public boolean isValid(String s) {
        // 用栈：左括号入栈，右括号检查栈顶是否匹配
        String lefts = "([{", rights = ")]}";
        Deque<Character> st = new ArrayDeque<>();
        for (char c : s.toCharArray()) {
            int li = lefts.indexOf(c);
            if (li >= 0) { st.push(c); continue; }
            int ri = rights.indexOf(c);
            if (st.isEmpty()) return false;
            char p = st.pop();
            if (lefts.indexOf(p) != ri) return false;
        }
        return st.isEmpty();
    }
}
