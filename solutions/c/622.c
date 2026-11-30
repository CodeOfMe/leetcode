// 622. Design Circular Queue
#include "common.h"

// 循环队列：用定长数组 + 头指针 + 计数实现，逻辑与哨兵循环链表等价。
typedef struct {
    int* data;
    int cap;     // 容量 k
    int size;    // 当前元素个数
    int head;    // 队头下标
} MyCircularQueue;

// 前向声明，便于 Front/Rear 调用 IsEmpty
bool myCircularQueueIsEmpty(MyCircularQueue* obj);

MyCircularQueue* myCircularQueueCreate(int k) {
    MyCircularQueue* obj = (MyCircularQueue*)malloc(sizeof(MyCircularQueue));
    obj->data = (int*)malloc(sizeof(int) * (k > 0 ? k : 1));
    obj->cap = k;
    obj->size = 0;
    obj->head = 0;
    return obj;
}

// 向队尾插入元素，队列满则失败
bool myCircularQueueEnQueue(MyCircularQueue* obj, int value) {
    if (obj->size < obj->cap) {
        int tail = (obj->head + obj->size) % obj->cap;
        obj->data[tail] = value;
        obj->size++;
        return true;
    }
    return false;
}

// 从队头删除元素，队列空则失败
bool myCircularQueueDeQueue(MyCircularQueue* obj) {
    if (obj->size > 0) {
        obj->head = (obj->head + 1) % obj->cap;
        obj->size--;
        return true;
    }
    return false;
}

// 队头元素，空则 -1
int myCircularQueueFront(MyCircularQueue* obj) {
    if (myCircularQueueIsEmpty(obj)) return -1;
    return obj->data[obj->head];
}

// 队尾元素，空则 -1
int myCircularQueueRear(MyCircularQueue* obj) {
    if (myCircularQueueIsEmpty(obj)) return -1;
    int tail = (obj->head + obj->size - 1) % obj->cap;
    return obj->data[tail];
}

bool myCircularQueueIsEmpty(MyCircularQueue* obj) {
    return obj->size == 0;
}

bool myCircularQueueIsFull(MyCircularQueue* obj) {
    return obj->size == obj->cap;
}

void myCircularQueueFree(MyCircularQueue* obj) {
    free(obj->data);
    free(obj);
}
