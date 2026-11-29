// 71. Simplify Path
import java.util.*;
class Solution {
    public String simplifyPath(String path) {
        // 按 '/' 切分，用栈处理 '.' 与 '..'
        Deque<String> stack = new ArrayDeque<>();
        for (String c : path.split("/")) {
            if (c.equals("..")) {
                if (!stack.isEmpty()) stack.pop();
            } else if (!c.isEmpty() && !c.equals(".")) {
                stack.push(c);
            }
        }
        StringBuilder sb = new StringBuilder();
        List<String> list = new ArrayList<>(stack);
        Collections.reverse(list);
        for (String s : list) sb.append("/").append(s);
        return sb.length() == 0 ? "/" : sb.toString();
    }
}
