// 225. Implement Stack using Queues
#include "common.h"

// 用动态数组当栈存储，栈顶在末尾，忠实还原 Python 里 append / pop 的语义
typedef struct {
    int* data;
    int size, cap;
} MyStack;

MyStack* myStackCreate() {
    MyStack* obj = (MyStack*)malloc(sizeof(MyStack));
    obj->cap = 16;
    obj->size = 0;
    obj->data = (int*)malloc(sizeof(int) * obj->cap);
    return obj;
}

void myStackPush(MyStack* obj, int x) {
    // 将元素 x 压入栈顶
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->data = (int*)realloc(obj->data, sizeof(int) * obj->cap);
    }
    obj->data[obj->size++] = x;
}

int myStackPop(MyStack* obj) {
    // 移除并返回栈顶元素
    return obj->data[--obj->size];
}

int myStackTop(MyStack* obj) {
    // 返回栈顶元素，不移除
    return obj->data[obj->size - 1];
}

bool myStackEmpty(MyStack* obj) {
    // 判断栈是否为空
    return obj->size == 0;
}

void myStackFree(MyStack* obj) {
    free(obj->data);
    free(obj);
}
