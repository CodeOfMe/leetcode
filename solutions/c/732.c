// 732. My Calendar III
#include "common.h"

// times 维护插入排序的 (pos, val) 对：开始时间权重 1，结束时间权重 -1
typedef struct {
    int pos;
    int val;
} Pair;

typedef struct {
    Pair* times;   // 按 (pos, val) 升序排列
    int size, cap;
} MyCalendarThree;

MyCalendarThree* myCalendarThreeCreate() {
    MyCalendarThree* obj = (MyCalendarThree*)malloc(sizeof(MyCalendarThree));
    obj->cap = 64; obj->size = 0;
    obj->times = (Pair*)malloc(sizeof(Pair) * obj->cap);
    return obj;
}

// 等价于 bisect.insort：找到 (pos, val) 的插入位置并保持升序
static void insort(MyCalendarThree* obj, int pos, int val) {
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->times = (Pair*)realloc(obj->times, sizeof(Pair) * obj->cap);
    }
    int i = obj->size;
    while (i > 0) {
        Pair* p = &obj->times[i - 1];
        if (p->pos > pos || (p->pos == pos && p->val > val)) {
            obj->times[i] = obj->times[i - 1];
            i--;
        } else {
            break;
        }
    }
    obj->times[i].pos = pos;
    obj->times[i].val = val;
    obj->size++;
}

int myCalendarThreeBook(MyCalendarThree* obj, int start, int end) {
    // 插入开始时间权重 1（增加一个活动），结束时间权重 -1（减少一个活动）
    insort(obj, start, 1);
    insort(obj, end, -1);

    int res = 0, cur = 0;
    for (int i = 0; i < obj->size; i++) {
        cur += obj->times[i].val;   // 累加当前活动数
        if (cur > res) res = cur;   // 更新最大重叠次数
    }
    return res;
}

void myCalendarThreeFree(MyCalendarThree* obj) {
    free(obj->times);
    free(obj);
}
