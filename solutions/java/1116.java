// 1116. Print Zero Even Odd
import java.util.concurrent.Semaphore;
import java.util.function.IntConsumer;

class ZeroEvenOdd {
    private final int n;
    // z 初始 1（先跑 zero），e/o 初始 0（阻塞），cur 记录当前数值序号
    private final Semaphore z = new Semaphore(1);
    private final Semaphore e = new Semaphore(0);
    private final Semaphore o = new Semaphore(0);
    private volatile int cur = 1;

    public ZeroEvenOdd(int n) {
        this.n = n;
    }

    // printNumber.accept(x) outputs "x", where x is an integer.
    public void zero(IntConsumer printNumber) throws InterruptedException {
        for (int i = 0; i < n; i++) {
            z.acquire();
            printNumber.accept(0);
            if ((cur & 1) == 1) {
                o.release();
            } else {
                e.release();
            }
        }
    }

    public void even(IntConsumer printNumber) throws InterruptedException {
        for (int i = 0; i < n / 2; i++) {
            e.acquire();
            printNumber.accept(cur);
            cur++;
            z.release();
        }
    }

    public void odd(IntConsumer printNumber) throws InterruptedException {
        for (int i = 0; i < n / 2 + n % 2; i++) {
            o.acquire();
            printNumber.accept(cur);
            cur++;
            z.release();
        }
    }
}
