// 284. Peeking Iterator
#include "common.h"

// 这是 Iterator 接口的最简定义（评测已实现，这里自洽定义）
class Iterator {
    vector<int> nums; size_t i = 0;
public:
    Iterator(vector<int> v) : nums(std::move(v)) {}
    bool hasNext() { return i < nums.size(); }
    int next() { return nums[i++]; }
};

// PeekingIterator: 提前缓存下一项，peek 只读不消费
class PeekingIterator {
    Iterator* it;
    bool has;
    int num;
public:
    PeekingIterator(Iterator* iterator) : it(iterator) {
        has = it->hasNext();              // 检查是否还有下一个元素
        num = has ? it->next() : 0;       // 获取下一个元素
    }

    // 查看但不移除队首元素
    int peek() { return num; }

    // 移除并返回当前项（即 peek 之后的下一项）
    int next() {
        int n = num;
        has = it->hasNext();              // 更新是否有下一个元素的状态
        if (has) num = it->next();        // 获取下一个元素
        return n;
    }

    // 检查是否还有未处理的元素
    bool hasNext() { return has; }
};
