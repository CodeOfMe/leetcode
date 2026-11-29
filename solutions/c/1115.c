// 1115. Print FooBar Alternately
#include "common.h"
#include <pthread.h>

// 互斥量 + 条件变量实现 foo/bar 交替，turn 表示轮到谁
typedef struct {
    int n;
    int turn;
    pthread_mutex_t mu;
    pthread_cond_t cv;
} FooBar;

FooBar* fooBarCreate(int n) {
    FooBar* obj = (FooBar*)malloc(sizeof(FooBar));
    obj->n = n;
    obj->turn = 0;
    pthread_mutex_init(&obj->mu, NULL);
    pthread_cond_init(&obj->cv, NULL);
    return obj;
}

void foo(FooBar* obj, void (*printFoo)(void)) {
    for (int i = 0; i < obj->n; i++) {
        pthread_mutex_lock(&obj->mu);
        while (obj->turn != 0)
            pthread_cond_wait(&obj->cv, &obj->mu);
        printFoo();
        obj->turn = 1;
        pthread_cond_broadcast(&obj->cv);
        pthread_mutex_unlock(&obj->mu);
    }
}

void bar(FooBar* obj, void (*printBar)(void)) {
    for (int i = 0; i < obj->n; i++) {
        pthread_mutex_lock(&obj->mu);
        while (obj->turn != 1)
            pthread_cond_wait(&obj->cv, &obj->mu);
        printBar();
        obj->turn = 0;
        pthread_cond_broadcast(&obj->cv);
        pthread_mutex_unlock(&obj->mu);
    }
}

void fooBarFree(FooBar* obj) {
    pthread_mutex_destroy(&obj->mu);
    pthread_cond_destroy(&obj->cv);
    free(obj);
}
