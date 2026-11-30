// 844. Backspace String Compare
import java.util.*;
class Solution {
    // 辅助函数：构建新字符串，忽略删除标记 '#'
    private String construct(String s) {
        StringBuilder sb = new StringBuilder();
        for (char c : s.toCharArray()) {
            if (c == '#' && sb.length() > 0) {
                sb.deleteCharAt(sb.length() - 1); // 退格
            } else if (c != '#') {
                sb.append(c); // 普通字符入栈
            }
        }
        return sb.toString();
    }

    // 比较两个字符串在执行删除操作后是否相等
    public boolean backspaceCompare(String S, String T) {
        return construct(S).equals(construct(T));
    }
}
