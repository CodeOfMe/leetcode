// 735. Asteroid Collision
import java.util.*;
class Solution {
    public int[] asteroidCollision(int[] asteroids) {
        // 使用栈来模拟碰撞过程
        // 中文：使用栈来模拟小行星碰撞的过程
        Deque<Integer> stack = new ArrayDeque<>();

        for (int asteroid : asteroids) {
            // 将当前小行星加入栈中
            stack.push(asteroid);

            // 只要栈中有两个元素且满足左正右负的情况，就进行碰撞检查
            while (stack.size() > 1 && secondLast(stack) > 0 && stack.peek() < 0) {
                int top = stack.pop();   // 右侧小行星
                int prev = stack.pop();  // 左侧小行星
                // 中文：如果右侧小行星的绝对值大于左侧，则右侧存活
                if (Math.abs(top) > prev) {
                    stack.push(top);
                }
                // 如果左侧小行星完全吸收右侧，二者都移除
                else if (Math.abs(top) == prev) {
                    // 二者都销毁，不压回
                }
                // 否则右侧被摧毁，保留左侧
                else {
                    stack.push(prev);
                }
            }
        }

        // 栈中元素自顶向下是逆序的，需要还原为时间顺序
        int[] res = new int[stack.size()];
        int idx = res.length - 1;
        while (!stack.isEmpty()) {
            res[idx--] = stack.pop();
        }
        return res;
    }

    // 获取栈顶下方第二个元素
    private int secondLast(Deque<Integer> stack) {
        Iterator<Integer> it = stack.iterator();
        it.next();
        return it.next();
    }
}
