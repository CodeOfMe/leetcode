// 155. Min Stack
#include "common.h"

// 每个栈元素同时记录该处的最小值，O(1) 取最小值
typedef struct {
    int* val;
    int* mn;
    int top, cap;
} MinStack;

MinStack* minStackCreate(void) {
    MinStack* obj = (MinStack*)malloc(sizeof(MinStack));
    obj->cap = 16;
    obj->top = 0;
    obj->val = (int*)malloc(sizeof(int) * obj->cap);
    obj->mn = (int*)malloc(sizeof(int) * obj->cap);
    return obj;
}

void minStackPush(MinStack* obj, int val) {
    if (obj->top == obj->cap) {
        obj->cap *= 2;
        obj->val = (int*)realloc(obj->val, sizeof(int) * obj->cap);
        obj->mn = (int*)realloc(obj->mn, sizeof(int) * obj->cap);
    }
    // 若 val 小于当前栈顶记录的最小值，则把 val 作为新的最小值压入
    int m = (obj->top == 0) ? val : obj->mn[obj->top - 1];
    if (obj->top > 0 && val < m) m = val;
    obj->val[obj->top] = val;
    obj->mn[obj->top] = m;
    obj->top++;
}

void minStackPop(MinStack* obj) {
    obj->top--;   // 弹出栈顶元素
}

int minStackTop(MinStack* obj) {
    return obj->val[obj->top - 1];   // 取栈顶但不弹出
}

int minStackGetMin(MinStack* obj) {
    return obj->mn[obj->top - 1];    // 返回当前栈中的最小值
}

void minStackFree(MinStack* obj) {
    free(obj->val);
    free(obj->mn);
    free(obj);
}
