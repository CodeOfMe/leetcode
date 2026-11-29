// 1114. 按序打印
#include "common.h"
#include <mutex>
#include <condition_variable>
class Foo {
private:
    std::mutex mtx;
    std::condition_variable cv;
    int stage = 0;  // 0: 等待 first, 1: 等待 second, 2: 等待 third

public:
    Foo() {
    }

    void first(std::function<void()> printFirst) {
        // 确保 first 先执行
        printFirst();
        // 发出信号，允许 second 执行
        {
            std::lock_guard<std::mutex> lk(mtx);
            stage = 1;
        }
        cv.notify_all();
    }

    void second(std::function<void()> printSecond) {
        // 等待 first 完成后执行 second
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return stage >= 1; });
        }
        printSecond();
        // 发出信号，允许 third 执行
        {
            std::lock_guard<std::mutex> lk(mtx);
            stage = 2;
        }
        cv.notify_all();
    }

    void third(std::function<void()> printThird) {
        // 等待 second 完成后执行 third
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [this] { return stage >= 2; });
        }
        printThird();
    }
};
