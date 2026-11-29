// 1115. 交替打印 FooBar
#include "common.h"
#include <mutex>
#include <condition_variable>
class FooBar {
private:
    int n;
    int turn = 0;  // 0 表示轮到 foo，1 表示轮到 bar
    std::mutex mtx;
    std::condition_variable cv;

public:
    FooBar(int n) : n(n) {
    }

    void foo(std::function<void()> printFoo) {
        // 输出"foo"。当轮到 foo 时执行。
        for (int i = 0; i < n; i++) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return turn == 0; });
            printFoo();
            turn = 1;  // 发布 bar 信号
            cv.notify_all();
        }
    }

    void bar(std::function<void()> printBar) {
        // 输出"bar"。当轮到 bar 时执行。
        for (int i = 0; i < n; i++) {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return turn == 1; });
            printBar();
            turn = 0;  // 发布 foo 信号
            cv.notify_all();
        }
    }
};
