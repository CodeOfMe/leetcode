// 1117. Building H2O
#include "common.h"
#include <pthread.h>

// 闸门式放行：每组分子最多放行 2 个 H，O 等满 2 个 H 后消费并释放名额
typedef struct {
    int H;   // 已放行、尚未被 O 消费的氢原子数
    pthread_mutex_t mu;
    pthread_cond_t cvH;
    pthread_cond_t cvO;
} H2O;

H2O* h2OCreate(void) {
    H2O* obj = (H2O*)malloc(sizeof(H2O));
    obj->H = 0;
    pthread_mutex_init(&obj->mu, NULL);
    pthread_cond_init(&obj->cvH, NULL);
    pthread_cond_init(&obj->cvO, NULL);
    return obj;
}

void hydrogen(H2O* obj, void (*releaseHydrogen)(void)) {
    pthread_mutex_lock(&obj->mu);
    while (obj->H >= 2)
        pthread_cond_wait(&obj->cvH, &obj->mu);
    obj->H++;
    releaseHydrogen();
    pthread_cond_broadcast(&obj->cvO);   // O 可能可以消费了
    pthread_mutex_unlock(&obj->mu);
}

void oxygen(H2O* obj, void (*releaseOxygen)(void)) {
    pthread_mutex_lock(&obj->mu);
    while (obj->H < 2)
        pthread_cond_wait(&obj->cvO, &obj->mu);
    obj->H -= 2;                          // 消费 2 个 H，腾出下一组名额
    releaseOxygen();
    pthread_cond_broadcast(&obj->cvH);
    pthread_mutex_unlock(&obj->mu);
}

void h2OFree(H2O* obj) {
    pthread_mutex_destroy(&obj->mu);
    pthread_cond_destroy(&obj->cvH);
    pthread_cond_destroy(&obj->cvO);
    free(obj);
}
