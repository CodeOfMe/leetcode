// 901. Online Stock Span
#include "common.h"

typedef struct {
    int* arr;       // 价格序列
    int* res;       // 对应权重（跨度）
    int len;
} StockSpanner;

StockSpanner* stockSpannerCreate() {
    StockSpanner* s = (StockSpanner*)malloc(sizeof(StockSpanner));
    s->arr = NULL; s->res = NULL; s->len = 0;
    return s;
}

int stockSpannerNext(StockSpanner* obj, int price) {
    int span;
    if (obj->len > 0 && obj->arr[obj->len - 1] > price) {
        span = 1;                                          // 前一日更贵，跨度为 1
    } else {
        int i = obj->len - 1;
        while (i >= 0) {
            if (obj->arr[i] <= price && obj->res[i]) i -= obj->res[i];  // 跳过可合并前段
            else break;
        }
        span = obj->len - i;
    }
    obj->arr = (int*)realloc(obj->arr, sizeof(int) * (obj->len + 1));
    obj->res = (int*)realloc(obj->res, sizeof(int) * (obj->len + 1));
    obj->arr[obj->len] = price;
    obj->res[obj->len] = span;
    obj->len++;
    return span;
}

void stockSpannerFree(StockSpanner* obj) {
    free(obj->arr); free(obj->res); free(obj);
}
