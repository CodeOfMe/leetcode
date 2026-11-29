// 150. Evaluate Reverse Polish Notation
import java.util.*;

class Solution {
    public int evalRPN(String[] tokens) {
        // 使用栈来处理逆波兰表达式
        Deque<Integer> stack = new ArrayDeque<>();

        for (String token : tokens) {
            // 如果当前token不是操作符，则将其转化为整数并压入栈中
            if (!(token.equals("+") || token.equals("-") || token.equals("*") || token.equals("/"))) {
                stack.push(Integer.parseInt(token));
            } else {
                // 弹出两个数字进行运算
                int num2 = stack.pop();
                int num1 = stack.pop();

                // 根据操作符执行相应的数学运算，并将结果重新压入栈中
                int last;
                if (token.equals("+")) {
                    last = num1 + num2;
                } else if (token.equals("-")) {
                    last = num1 - num2;
                } else if (token.equals("*")) {
                    last = num1 * num2;
                } else {
                    // 整除，向零取整，与 Python int(a/b) 一致
                    last = num1 / num2;
                }

                stack.push(last);
            }
        }

        // 最后栈中仅剩一个元素即为计算结果
        return stack.pop();
    }
}
