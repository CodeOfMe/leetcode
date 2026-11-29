// 1117. Building H2O
import java.util.concurrent.locks.ReentrantLock;

class H2O {
    private int H = 0;
    private int O = 0;
    private final ReentrantLock mu = new ReentrantLock();
    private Runnable releaseHydrogen;
    private Runnable releaseOxygen;

    public H2O() {
    }

    public void hydrogen(Runnable releaseHydrogen) throws InterruptedException {
        mu.lock();
        try {
            this.releaseHydrogen = releaseHydrogen;
            H++;
            output();
        } finally {
            mu.unlock();
        }
    }

    public void oxygen(Runnable releaseOxygen) throws InterruptedException {
        mu.lock();
        try {
            this.releaseOxygen = releaseOxygen;
            O++;
            output();
        } finally {
            mu.unlock();
        }
    }

    // 只要凑够 2 个 H 和 1 个 O 就释放一个水分子
    private void output() {
        while (H >= 2 && O >= 1) {
            releaseHydrogen.run();
            releaseHydrogen.run();
            releaseOxygen.run();
            H -= 2;
            O -= 1;
        }
    }
}
