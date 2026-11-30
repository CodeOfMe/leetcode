// 1003. Check If Word Is Valid After Substitutions
import java.util.*;

class Solution {
    public boolean isValid(String S) {
        // 栈模拟：判断字符串 S 是否由合法的 "abc" 子串组成
        Deque<Character> stack = new ArrayDeque<>();
        for (char ch : S.toCharArray()) {
            if (ch == 'c') {
                // 检查栈顶两个元素是否为 'a' 和 'b'
                if (stack.size() < 2) return false;
                char top = stack.pop();
                char second = stack.pop();
                if (second != 'a' || top != 'b') return false;
            } else {
                stack.push(ch); // 其他字符直接入栈
            }
        }
        return stack.isEmpty(); // 栈为空则表示所有合法子串匹配成功
    }
}
