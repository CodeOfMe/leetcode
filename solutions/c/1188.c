// 1188. Design Bounded Blocking Queue
#include "common.h"
#include <pthread.h>

// 用互斥锁 + 两个条件变量实现阻塞队列，对应 Python 里的两个信号量
typedef struct {
    int capacity;
    int* data;
    int head, tail, count;
    pthread_mutex_t lock;
    pthread_cond_t not_full;   // 对应 pushing 信号量（有空位）
    pthread_cond_t not_empty;  // 对应 pulling 信号量（有元素）
} BoundedBlockingQueue;

BoundedBlockingQueue* bbqCreate(int capacity) {
    BoundedBlockingQueue* q = (BoundedBlockingQueue*)malloc(sizeof(BoundedBlockingQueue));
    q->capacity = capacity;
    q->data = (int*)malloc(sizeof(int) * capacity);
    q->head = q->tail = q->count = 0;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->not_full, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    return q;
}

// 入队：阻塞直到有空余空间
void bbqEnqueue(BoundedBlockingQueue* obj, int element) {
    pthread_mutex_lock(&obj->lock);
    while (obj->count == obj->capacity)
        pthread_cond_wait(&obj->not_full, &obj->lock);
    obj->data[obj->tail] = element;
    obj->tail = (obj->tail + 1) % obj->capacity;
    obj->count++;
    pthread_cond_signal(&obj->not_empty);
    pthread_mutex_unlock(&obj->lock);
}

// 出队：阻塞直到有元素可取
int bbqDequeue(BoundedBlockingQueue* obj) {
    pthread_mutex_lock(&obj->lock);
    while (obj->count == 0)
        pthread_cond_wait(&obj->not_empty, &obj->lock);
    int val = obj->data[obj->head];
    obj->head = (obj->head + 1) % obj->capacity;
    obj->count--;
    pthread_cond_signal(&obj->not_full);
    pthread_mutex_unlock(&obj->lock);
    return val;
}

int bbqSize(BoundedBlockingQueue* obj) {
    pthread_mutex_lock(&obj->lock);
    int s = obj->count;
    pthread_mutex_unlock(&obj->lock);
    return s;
}

void bbqFree(BoundedBlockingQueue* obj) {
    pthread_mutex_destroy(&obj->lock);
    pthread_cond_destroy(&obj->not_full);
    pthread_cond_destroy(&obj->not_empty);
    free(obj->data);
    free(obj);
}
