// 284. Peeking Iterator
#include "common.h"

// 这是 Iterator 接口的最简实现（评测已提供，这里自洽定义）
typedef struct {
    int* nums;
    int n, i;
} Iterator;

bool iterHasNext(Iterator* it) { return it->i < it->n; }
int iterNext(Iterator* it) { return it->nums[it->i++]; }

// PeekingIterator: 提前缓存下一项，peek 只读不消费
typedef struct {
    Iterator* it;
    bool has;
    int num;
} PeekingIterator;

PeekingIterator* peekingIteratorConstructor(Iterator* iterator) {
    PeekingIterator* obj = (PeekingIterator*)malloc(sizeof(PeekingIterator));
    obj->it = iterator;
    obj->has = iterHasNext(iterator);     // 检查是否还有下一个元素
    obj->num = obj->has ? iterNext(iterator) : 0;  // 获取下一个元素
    return obj;
}

// 查看但不移除队首元素
int peekingIteratorPeek(PeekingIterator* obj) { return obj->num; }

// 移除并返回当前项（即 peek 之后的下一项）
int peekingIteratorNext(PeekingIterator* obj) {
    int n = obj->num;
    obj->has = iterHasNext(obj->it);      // 更新是否有下一个元素的状态
    if (obj->has) obj->num = iterNext(obj->it);  // 获取下一个元素
    return n;
}

// 检查是否还有未处理的元素
bool peekingIteratorHasNext(PeekingIterator* obj) { return obj->has; }
