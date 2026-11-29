// 1106. Parsing A Boolean Expression
import java.util.*;
class Solution {
    public boolean parseBoolExpr(String expression) {
        // 栈里混放 Boolean（已计算的值）和 Character（运算符/左括号）
        Deque<Object> stack = new ArrayDeque<>();
        for (int i = 0; i < expression.length(); i++) {
            char c = expression.charAt(i);
            if (c == ')') {
                // 把当前括号内的所有布尔值收集到 cache
                List<Boolean> cache = new ArrayList<>();
                while (!(stack.peek() instanceof Character) || (Character) stack.peek() != '(') {
                    cache.add((Boolean) stack.pop());
                }
                stack.pop(); // 弹出 '('
                char op = (Character) stack.pop();
                if (op == '&') {
                    boolean r = true;
                    for (boolean b : cache) r &= b;
                    stack.push(r);
                } else if (op == '|') {
                    boolean r = false;
                    for (boolean b : cache) r |= b;
                    stack.push(r);
                } else { // '!'
                    stack.push(!cache.remove(cache.size() - 1));
                }
            } else if (c != ',') {
                // 't'/'f' 转 Boolean，其它（& | ! (）作为 Character 入栈
                if (c == 't') stack.push(true);
                else if (c == 'f') stack.push(false);
                else stack.push(c);
            }
        }
        return (Boolean) stack.pop();
    }
}
