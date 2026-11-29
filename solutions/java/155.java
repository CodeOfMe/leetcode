// 155. Min Stack
import java.util.*;

class MinStack {
    // 每个元素存 [值, 当前栈内最小值]
    Deque<int[]> data;

    public MinStack() {
        data = new ArrayDeque<>();
    }

    // 将元素 x 压入栈中。如果 x 小于当前栈顶的最小值，则将 x 作为新的最小值压入。
    public void push(int x) {
        if (data.isEmpty() || x < data.peek()[1]) {
            data.push(new int[]{x, x});
        } else {
            data.push(new int[]{x, data.peek()[1]});
        }
    }

    // 弹出栈顶元素。
    public void pop() {
        data.pop();
    }

    // 获取当前栈顶的值，但不弹出它。
    public int top() {
        return data.peek()[0];
    }

    // 返回当前栈中的最小值。
    public int getMin() {
        return data.peek()[1];
    }
}
