// 232. Implement Queue using Stacks
import java.util.*;

class MyQueue {
    // 用动态数组当存储，队首在前，忠实还原 Python 里 append / pop(0) 的语义
    List<Integer> data;
    int head;

    public MyQueue() {
        data = new ArrayList<>();
        head = 0;
    }

    // 将元素 x 添加到队列末尾
    public void push(int x) {
        data.add(x);
    }

    // 移除并返回队列前端的元素
    public int pop() {
        int front = data.get(head);
        head++;
        return front;
    }

    // 返回队列前端的元素，不移除它
    public int peek() {
        return data.get(head);
    }

    // 检查队列是否为空
    public boolean empty() {
        return head == data.size();
    }
}
