// 622. Design Circular Queue
import java.util.*;

class MyCircularQueue {
    private int[] data;   // 定长数组
    private int cap;      // 容量 k
    private int size;     // 当前元素个数
    private int head;     // 队头下标

    // 初始化循环队列，大小为 k
    public MyCircularQueue(int k) {
        data = new int[Math.max(k, 1)];
        cap = k;
        size = 0;
        head = 0;
    }

    // 向队尾插入一个元素，队列满则返回 false
    public boolean enQueue(int value) {
        if (size < cap) {
            int tail = (head + size) % cap;
            data[tail] = value;
            size++;
            return true;
        }
        return false;
    }

    // 从队头删除一个元素，队列空则返回 false
    public boolean deQueue() {
        if (size > 0) {
            head = (head + 1) % cap;
            size--;
            return true;
        }
        return false;
    }

    // 队头元素，空则 -1
    public int Front() {
        if (isEmpty()) return -1;
        return data[head];
    }

    // 队尾元素，空则 -1
    public int Rear() {
        if (isEmpty()) return -1;
        return data[(head + size - 1) % cap];
    }

    // 队列是否为空
    public boolean isEmpty() { return size == 0; }

    // 队列是否已满
    public boolean isFull() { return size == cap; }
}
