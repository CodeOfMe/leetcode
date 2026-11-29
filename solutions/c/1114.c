// 1114. Print in Order
#include "common.h"
#include <pthread.h>

// 用互斥量 + 条件变量模拟信号量，保证 first -> second -> third 的顺序
typedef struct {
    int stage;
    pthread_mutex_t mu;
    pthread_cond_t cv;
} Foo;

Foo* fooCreate() {
    Foo* obj = (Foo*)malloc(sizeof(Foo));
    obj->stage = 0;
    pthread_mutex_init(&obj->mu, NULL);
    pthread_cond_init(&obj->cv, NULL);
    return obj;
}

void first(Foo* obj, void (*printFirst)(void)) {
    pthread_mutex_lock(&obj->mu);
    printFirst();
    obj->stage = 1;
    pthread_cond_broadcast(&obj->cv);
    pthread_mutex_unlock(&obj->mu);
}

void second(Foo* obj, void (*printSecond)(void)) {
    pthread_mutex_lock(&obj->mu);
    while (obj->stage < 1)
        pthread_cond_wait(&obj->cv, &obj->mu);
    printSecond();
    obj->stage = 2;
    pthread_cond_broadcast(&obj->cv);
    pthread_mutex_unlock(&obj->mu);
}

void third(Foo* obj, void (*printThird)(void)) {
    pthread_mutex_lock(&obj->mu);
    while (obj->stage < 2)
        pthread_cond_wait(&obj->cv, &obj->mu);
    printThird();
    pthread_mutex_unlock(&obj->mu);
}

void fooFree(Foo* obj) {
    pthread_mutex_destroy(&obj->mu);
    pthread_cond_destroy(&obj->cv);
    free(obj);
}
