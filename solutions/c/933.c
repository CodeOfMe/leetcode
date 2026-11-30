// 933. Number of Recent Calls
#include "common.h"

// 单调队列保存最近 3000ms 内的时间戳，头尾分别是旧/新
typedef struct {
    int* data;
    int head, tail, cap;
} RecentCounter;

RecentCounter* recentCounterCreate(void) {
    RecentCounter* obj = (RecentCounter*)malloc(sizeof(RecentCounter));
    obj->cap = 4096;
    obj->data = (int*)malloc(sizeof(int) * obj->cap);
    obj->head = obj->tail = 0;
    return obj;
}

int recentCounterPing(RecentCounter* obj, int t) {
    // 队首被消耗完后把整段往前搬，保证数组不会溢出
    if (obj->head > 0 && obj->head == obj->tail) { obj->head = obj->tail = 0; }
    if (obj->tail == obj->cap) {
        int m = obj->tail - obj->head;
        memmove(obj->data, obj->data + obj->head, sizeof(int) * m);
        obj->head = 0; obj->tail = m;
        obj->cap *= 2;
        obj->data = (int*)realloc(obj->data, sizeof(int) * obj->cap);
    }
    obj->data[obj->tail++] = t;
    while (obj->head < obj->tail && obj->data[obj->head] < t - 3000) obj->head++;
    return obj->tail - obj->head;
}

void recentCounterFree(RecentCounter* obj) {
    free(obj->data);
    free(obj);
}
