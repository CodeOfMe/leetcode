// 402. Remove K Digits
import java.util.*;
class Solution {
    public String removeKdigits(String num, int k) {
        // 单调栈：若还能删(k>0)且栈顶比当前数字大就弹出栈顶，保证结果尽量小
        Deque<Character> out = new ArrayDeque<>();
        for (char digit : num.toCharArray()) {
            while (k > 0 && !out.isEmpty() && out.peekLast() > digit) {
                out.pollLast();
                k--;
            }
            out.addLast(digit);
        }
        // 若还有剩余 k，从末尾删掉
        while (k > 0 && !out.isEmpty()) {
            out.pollLast();
            k--;
        }
        // 去前导零
        StringBuilder sb = new StringBuilder();
        for (char c : out) sb.append(c);
        int start = 0;
        while (start < sb.length() && sb.charAt(start) == '0') start++;
        String res = sb.substring(start);
        return res.isEmpty() ? "0" : res;
    }
}
