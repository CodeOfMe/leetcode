// 1116. 打印零与奇偶数
#include "common.h"
#include <mutex>
#include <condition_variable>
class ZeroEvenOdd {
private:
    int n;
    int cur = 1;   // 记录当前要打印的数值序号
    int turn = 0;  // 0: zero, 1: even, 2: odd；初始保证首次执行的是 zero
    std::mutex mtx;
    std::condition_variable cv;

public:
    ZeroEvenOdd(int n) : n(n) {
    }

    // 打印零的方法。
    void zero(std::function<void(int)> printNumber) {
        for (int i = 0; i < n; i++) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return turn == 0; });
            printNumber(0);
            // 如果 cur 是奇数则轮到 odd，否则轮到 even
            turn = (cur % 2 == 1) ? 2 : 1;
            cv.notify_all();
        }
    }

    // 打印偶数的方法。
    void even(std::function<void(int)> printNumber) {
        for (int i = 0; i < n / 2; i++) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return turn == 1; });
            printNumber(cur);
            cur += 1;
            turn = 0;  // 打印完后交回 zero 方法
            cv.notify_all();
        }
    }

    // 打印奇数的方法。
    void odd(std::function<void(int)> printNumber) {
        for (int i = 0; i < n / 2 + n % 2; i++) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return turn == 2; });
            printNumber(cur);
            cur += 1;
            turn = 0;  // 打印完后交回 zero 方法
            cv.notify_all();
        }
    }
};
