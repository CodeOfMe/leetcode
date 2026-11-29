// 641. Design Circular Deque
#include "common.h"

// 用循环数组实现双端队列：head 指向队首，count 记录当前元素个数
typedef struct {
    int* arr;
    int k;
    int head;
    int count;
} MyCircularDeque;

MyCircularDeque* myCircularDequeCreate(int k) {
    MyCircularDeque* obj = (MyCircularDeque*)malloc(sizeof(MyCircularDeque));
    obj->arr = (int*)malloc(sizeof(int) * k);
    obj->k = k;
    obj->head = 0;
    obj->count = 0;
    return obj;
}

bool myCircularDequeInsertFront(MyCircularDeque* obj, int value) {
    if (obj->count == obj->k) return false;
    obj->head = (obj->head - 1 + obj->k) % obj->k;
    obj->arr[obj->head] = value;
    obj->count++;
    return true;
}

bool myCircularDequeInsertLast(MyCircularDeque* obj, int value) {
    if (obj->count == obj->k) return false;
    obj->arr[(obj->head + obj->count) % obj->k] = value;
    obj->count++;
    return true;
}

bool myCircularDequeDeleteFront(MyCircularDeque* obj) {
    if (obj->count == 0) return false;
    obj->head = (obj->head + 1) % obj->k;
    obj->count--;
    return true;
}

bool myCircularDequeDeleteLast(MyCircularDeque* obj) {
    if (obj->count == 0) return false;
    obj->count--;
    return true;
}

int myCircularDequeGetFront(MyCircularDeque* obj) {
    if (obj->count == 0) return -1;
    return obj->arr[obj->head];
}

int myCircularDequeGetRear(MyCircularDeque* obj) {
    if (obj->count == 0) return -1;
    return obj->arr[(obj->head + obj->count - 1) % obj->k];
}

bool myCircularDequeIsEmpty(MyCircularDeque* obj) {
    return obj->count == 0;
}

bool myCircularDequeIsFull(MyCircularDeque* obj) {
    return obj->count == obj->k;
}

void myCircularDequeFree(MyCircularDeque* obj) {
    free(obj->arr);
    free(obj);
}
