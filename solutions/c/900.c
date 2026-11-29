// 900. RLE Iterator
#include "common.h"

typedef struct {
    int* buf;       // 逆序缓冲：buf[size-1]=A[0] 第一段 count，buf[size-2]=A[1] 第一段 value
    int size;
    int last;
} RLEIterator;

RLEIterator* rLEIteratorCreate(int* A, int ASize) {
    RLEIterator* r = (RLEIterator*)malloc(sizeof(RLEIterator));
    r->buf = (int*)malloc(sizeof(int) * (ASize > 0 ? ASize : 1));
    for (int i = 0; i < ASize; i++) r->buf[i] = A[ASize - 1 - i];   // 逆序存储 A[::-1]
    r->size = ASize;
    r->last = -1;
    return r;
}

int rLEIteratorNext(RLEIterator* obj, int n) {
    while (obj->size > 0 && obj->buf[obj->size - 1] <= n) {
        if (obj->buf[obj->size - 1])                       // 数量>0 时更新 last
            obj->last = obj->buf[obj->size - 2];
        n -= obj->buf[obj->size - 1];
        obj->size -= 2;                                    // pop count 与 value
    }
    if (n && obj->size > 0) {                              // 还有剩余
        obj->buf[obj->size - 1] -= n;                      // 更新剩余解压次数
        obj->last = obj->buf[obj->size - 2];
    }
    return obj->size > 0 ? obj->last : -1;
}

void rLEIteratorFree(RLEIterator* obj) {
    free(obj->buf); free(obj);
}
