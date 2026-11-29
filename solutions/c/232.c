// 232. Implement Queue using Stacks
#include "common.h"

// 用动态数组当存储，队首在前，忠实还原 Python 里 append / pop(0) 的语义
typedef struct {
    int* data;
    int head, size, cap;
} MyQueue;

MyQueue* myQueueCreate() {
    MyQueue* obj = (MyQueue*)malloc(sizeof(MyQueue));
    obj->cap = 16;
    obj->data = (int*)malloc(sizeof(int) * obj->cap);
    obj->head = 0;
    obj->size = 0;
    return obj;
}

void myQueuePush(MyQueue* obj, int x) {
    if (obj->head + obj->size == obj->cap) {
        obj->cap *= 2;
        obj->data = (int*)realloc(obj->data, sizeof(int) * obj->cap);
    }
    obj->data[obj->head + obj->size] = x;
    obj->size++;
}

int myQueuePop(MyQueue* obj) {
    int front = obj->data[obj->head];  // 取出队首
    obj->head++;
    obj->size--;
    return front;
}

int myQueuePeek(MyQueue* obj) { return obj->data[obj->head]; }

bool myQueueEmpty(MyQueue* obj) { return obj->size == 0; }

void myQueueFree(MyQueue* obj) {
    free(obj->data);
    free(obj);
}
