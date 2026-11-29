// 641. Design Circular Deque
import java.util.*;

// 用循环数组实现双端队列：head 指向队首，cnt 记录当前元素个数
class MyCircularDeque {
    private int[] arr;
    private int k, head, cnt;

    public MyCircularDeque(int k) {
        arr = new int[k];
        this.k = k;
        head = 0;
        cnt = 0;
    }

    public boolean insertFront(int value) {
        if (cnt == k) return false;
        head = (head - 1 + k) % k;
        arr[head] = value;
        cnt++;
        return true;
    }

    public boolean insertLast(int value) {
        if (cnt == k) return false;
        arr[(head + cnt) % k] = value;
        cnt++;
        return true;
    }

    public boolean deleteFront() {
        if (cnt == 0) return false;
        head = (head + 1) % k;
        cnt--;
        return true;
    }

    public boolean deleteLast() {
        if (cnt == 0) return false;
        cnt--;
        return true;
    }

    public int getFront() {
        if (cnt == 0) return -1;
        return arr[head];
    }

    public int getRear() {
        if (cnt == 0) return -1;
        return arr[(head + cnt - 1) % k];
    }

    public boolean isEmpty() { return cnt == 0; }

    public boolean isFull() { return cnt == k; }
}
