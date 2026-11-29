// 715. Range Module
#include "common.h"

typedef struct {
    int _X[6005];
    int size;
} RangeModule;

RangeModule* rangeModuleCreate() {
    RangeModule* obj = (RangeModule*)malloc(sizeof(RangeModule));
    obj->size = 0;
    return obj;
}

// 低位与高位二分查找（模仿 Python bisect_left / bisect_right）
static int bl(RangeModule* o, int v) {
    int lo = 0, hi = o->size;
    while (lo < hi) { int m = (lo + hi) / 2; if (o->_X[m] < v) lo = m + 1; else hi = m; }
    return lo;
}
static int br(RangeModule* o, int v) {
    int lo = 0, hi = o->size;
    while (lo < hi) { int m = (lo + hi) / 2; if (o->_X[m] <= v) lo = m + 1; else hi = m; }
    return lo;
}

// 用 add 替换 _X[i:j]
static void splice(RangeModule* o, int i, int j, int* add, int addLen) {
    int* tmp = (int*)malloc(sizeof(int) * (o->size + addLen + 1));
    int t = 0;
    for (int k = 0; k < i; k++) tmp[t++] = o->_X[k];
    for (int k = 0; k < addLen; k++) tmp[t++] = add[k];
    for (int k = j; k < o->size; k++) tmp[t++] = o->_X[k];
    for (int k = 0; k < t; k++) o->_X[k] = tmp[k];
    o->size = t;
    free(tmp);
}

// 添加范围 [left, right)
void rangeModuleAddRange(RangeModule* obj, int left, int right) {
    int i = bl(obj, left), j = br(obj, right);
    int add[2], addLen = 0;
    if (i % 2 == 0) add[addLen++] = left;
    if (j % 2 == 0) add[addLen++] = right;
    splice(obj, i, j, add, addLen);
}

// 查询 [left, right) 是否全部被覆盖
bool rangeModuleQueryRange(RangeModule* obj, int left, int right) {
    int i = br(obj, left), j = bl(obj, right);
    return i == j && i % 2 == 1;
}

// 移除范围 [left, right)
void rangeModuleRemoveRange(RangeModule* obj, int left, int right) {
    int i = bl(obj, left), j = br(obj, right);
    int add[2], addLen = 0;
    if (i % 2 == 1) add[addLen++] = left;
    if (j % 2 == 1) add[addLen++] = right;
    splice(obj, i, j, add, addLen);
}

void rangeModuleFree(RangeModule* obj) { free(obj); }
