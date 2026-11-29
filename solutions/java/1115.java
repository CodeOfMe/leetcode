// 1115. Print FooBar Alternately
import java.util.concurrent.Semaphore;

class FooBar {
    private final int n;
    private final Semaphore f = new Semaphore(1); // foo 初始可执行
    private final Semaphore b = new Semaphore(0); // bar 初始阻塞

    public FooBar(int n) {
        this.n = n;
    }

    public void foo(Runnable printFoo) throws InterruptedException {
        for (int i = 0; i < n; i++) {
            f.acquire();
            // printFoo.run() outputs "foo". Do not change or remove this line.
            printFoo.run();
            b.release();
        }
    }

    public void bar(Runnable printBar) throws InterruptedException {
        for (int i = 0; i < n; i++) {
            b.acquire();
            // printBar.run() outputs "bar". Do not change or remove this line.
            printBar.run();
            f.release();
        }
    }
}
