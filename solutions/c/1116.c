// 1116. Print Zero Even Odd
#include "common.h"
#include <pthread.h>

// 用条件变量在 zero / even / odd 三个线程间传递执行权，cur 为当前待打印的数字
typedef struct {
    int n;
    int cur;
    pthread_mutex_t mu;
    pthread_cond_t cv;
} ZeroEvenOdd;

ZeroEvenOdd* zeroEvenOddCreate(int n) {
    ZeroEvenOdd* obj = (ZeroEvenOdd*)malloc(sizeof(ZeroEvenOdd));
    obj->n = n;
    obj->cur = 1;
    pthread_mutex_init(&obj->mu, NULL);
    pthread_cond_init(&obj->cv, NULL);
    return obj;
}

// zero 先轮到（cur 初始为 1），打印 0 后按 cur 奇偶放行 odd/even
void zero(ZeroEvenOdd* obj, void (*printNumber)(int)) {
    for (int i = 0; i < obj->n; i++) {
        pthread_mutex_lock(&obj->mu);
        while (obj->cur != i + 1)
            pthread_cond_wait(&obj->cv, &obj->mu);
        printNumber(0);
        pthread_cond_broadcast(&obj->cv);
        pthread_mutex_unlock(&obj->mu);
    }
}

void even(ZeroEvenOdd* obj, void (*printNumber)(int)) {
    for (int i = 2; i <= obj->n; i += 2) {
        pthread_mutex_lock(&obj->mu);
        while (obj->cur != i)
            pthread_cond_wait(&obj->cv, &obj->mu);
        printNumber(i);
        obj->cur++;
        pthread_cond_broadcast(&obj->cv);
        pthread_mutex_unlock(&obj->mu);
    }
}

void odd(ZeroEvenOdd* obj, void (*printNumber)(int)) {
    for (int i = 1; i <= obj->n; i += 2) {
        pthread_mutex_lock(&obj->mu);
        while (obj->cur != i)
            pthread_cond_wait(&obj->cv, &obj->mu);
        printNumber(i);
        obj->cur++;
        pthread_cond_broadcast(&obj->cv);
        pthread_mutex_unlock(&obj->mu);
    }
}

void zeroEvenOddFree(ZeroEvenOdd* obj) {
    pthread_mutex_destroy(&obj->mu);
    pthread_cond_destroy(&obj->cv);
    free(obj);
}
