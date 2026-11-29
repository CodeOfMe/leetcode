// 1130. Minimum Cost Tree From Leaf Values
import java.util.*;
class Solution {
    public int mctFromLeafValues(int[] A) {
        int res = 0;
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(Integer.MAX_VALUE); // 哨兵，对应 float('inf')
        for (int a : A) {
            while (stack.peek() <= a) { // 栈顶 <= 当前元素则弹出
                int mid = stack.pop();
                res += mid * Math.min(stack.peek(), a);
            }
            stack.push(a);
        }
        while (stack.size() > 2) { // 剩余元素继续累加
            res += stack.pop() * stack.peek();
        }
        return res;
    }
}
