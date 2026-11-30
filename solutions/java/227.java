// 227. Basic Calculator II
import java.util.*;
class Solution {
    // 注：python3/227.py 原文件存在运行时错误（num 未初始化等），
    // 这里按其结构意图忠实移植：栈保存数字，* / 立即结算，最后对栈求和。
    public int calculate(String s) {
        Deque<Integer> stack = new ArrayDeque<>();
        long num = 0;
        char op = '+'; // 上一个运算符
        for (int i = 0; i <= s.length(); i++) {
            char c = (i < s.length()) ? s.charAt(i) : '+';
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c - '0');
            } else if (c != ' ') {
                // 用上一个运算符把 num 压栈（* / 立即结算）
                switch (op) {
                    case '+': stack.push((int) num); break;
                    case '-': stack.push((int) -num); break;
                    case '*': stack.push((int) (stack.pop() * num)); break;
                    default:  stack.push((int) ((long) stack.pop() / num)); break; // 整除向零截断
                }
                num = 0;
                op = c;
            }
        }
        int sum = 0;
        for (int v : stack) sum += v;
        return sum;
    }
}
