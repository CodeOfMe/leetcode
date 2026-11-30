// 394. Decode String
import java.util.*;
class Solution {
    public String decodeString(String s) {
        // 解码字符串的实现。使用栈来帮助处理嵌套的括号结构。
        Deque<Object[]> stack = new ArrayDeque<>(); // 存 (string, num) 对
        int num = 0;
        StringBuilder str = new StringBuilder();
        for (char c : s.toCharArray()) {
            // 遇到左括号时，将当前累积的数和字符串压入栈中，并重置它们
            if (c == '[') {
                stack.push(new Object[]{str.toString(), num});
                num = 0;
                str = new StringBuilder();
            }
            // 遇到右括号时，从栈中弹出上一个数和字符串，并更新当前的解码结果
            else if (c == ']') {
                Object[] top = stack.pop();
                String preString = (String) top[0];
                int preNum = (int) top[1];
                String cur = str.toString();
                StringBuilder res = new StringBuilder(preString);
                for (int r = 0; r < preNum; r++) res.append(cur);
                str = res;
            }
            // 当前字符是数字时，构建数字
            else if (Character.isDigit(c)) {
                num = num * 10 + (c - '0');
            }
            // 其他情况下直接拼接当前字符
            else {
                str.append(c);
            }
        }
        return str.toString();
    }
}
