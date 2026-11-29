// 1188. Design Bounded Blocking Queue
#include "common.h"
#include <condition_variable>
#include <mutex>

// 用互斥锁 + 两个条件变量实现阻塞队列，对应 Python 里的两个信号量
class BoundedBlockingQueue {
    int capacity_;
    deque<int> q_;
    mutex mtx_;
    condition_variable not_full_;   // 有空位
    condition_variable not_empty_;  // 有元素
public:
    BoundedBlockingQueue(int capacity) : capacity_(capacity) {}

    // 入队：阻塞直到有空余空间
    void enqueue(int element) {
        unique_lock<mutex> lk(mtx_);
        not_full_.wait(lk, [&] { return (int)q_.size() < capacity_; });
        q_.push_back(element);
        not_empty_.notify_one();
    }

    // 出队：阻塞直到有元素可取
    int dequeue() {
        unique_lock<mutex> lk(mtx_);
        not_empty_.wait(lk, [&] { return !q_.empty(); });
        int val = q_.front();
        q_.pop_front();
        not_full_.notify_one();
        return val;
    }

    int size() {
        lock_guard<mutex> lk(mtx_);
        return (int)q_.size();
    }
};
