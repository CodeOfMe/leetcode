// 1117. H2O 生成
#include "common.h"
#include <mutex>
class H2O {
private:
    int H = 0;  // 氢原子数量
    int O = 0;  // 氧原子数量
    std::mutex mu;  // 保证线程安全
    std::function<void()> releaseH;
    std::function<void()> releaseO;

public:
    H2O() {
    }

    // 模拟添加一个氢原子。
    void hydrogen(std::function<void()> releaseHydrogen) {
        releaseH = releaseHydrogen;
        std::lock_guard<std::mutex> lk(mu);
        H += 1;
        output();
    }

    // 模拟添加一个氧原子。
    void oxygen(std::function<void()> releaseOxygen) {
        releaseO = releaseOxygen;
        std::lock_guard<std::mutex> lk(mu);
        O += 1;
        output();
    }

private:
    // 检查并按水分子的组合（2H + 1O）释放原子。
    void output() {
        while (ok()) {
            // 每次释放两个氢原子和一个氧原子形成水分子
            for (int i = 0; i < 2; i++) releaseH();
            releaseO();
            H -= 2;
            O -= 1;
        }
    }

    // 判断是否有足够的氢和氧原子构成一个水分子。
    bool ok() {
        return H >= 2 && O >= 1;
    }
};
