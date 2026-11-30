// 225. Implement Stack using Queues
import java.util.*;

class MyStack {
    // 用动态数组当栈存储，栈顶在末尾，忠实还原 Python 里 append / pop 的语义
    List<Integer> data;

    public MyStack() {
        data = new ArrayList<>();
    }

    // 将元素 x 压入栈顶
    public void push(int x) {
        data.add(x);
    }

    // 移除并返回栈顶元素
    public int pop() {
        return data.remove(data.size() - 1);
    }

    // 返回栈顶元素，不移除
    public int top() {
        return data.get(data.size() - 1);
    }

    // 判断栈是否为空
    public boolean empty() {
        return data.isEmpty();
    }
}
