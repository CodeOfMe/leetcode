// 1188. Design Bounded Blocking Queue
import java.util.*;
import java.util.concurrent.locks.*;

// 用 ReentrantLock + 两个 Condition 实现阻塞队列，对应 Python 里的两个信号量
class BoundedBlockingQueue {
    private final int capacity;
    private final Deque<Integer> queue = new ArrayDeque<>();
    private final ReentrantLock lock = new ReentrantLock();
    private final Condition notFull = lock.newCondition();   // 有空位
    private final Condition notEmpty = lock.newCondition();  // 有元素

    public BoundedBlockingQueue(int capacity) {
        this.capacity = capacity;
    }

    // 入队：阻塞直到有空余空间
    public void enqueue(int element) throws InterruptedException {
        lock.lock();
        try {
            while (queue.size() == capacity) notFull.await();
            queue.addLast(element);
            notEmpty.signal();
        } finally {
            lock.unlock();
        }
    }

    // 出队：阻塞直到有元素可取
    public int dequeue() throws InterruptedException {
        lock.lock();
        try {
            while (queue.isEmpty()) notEmpty.await();
            int val = queue.removeFirst();
            notFull.signal();
            return val;
        } finally {
            lock.unlock();
        }
    }

    public int size() {
        lock.lock();
        try {
            return queue.size();
        } finally {
            lock.unlock();
        }
    }
}
