// 731. My Calendar II
#include "common.h"

typedef struct {
    int s, e;
} Interval;

typedef struct {
    Interval* overlaps;   // 重叠区间列表（存在双重预订的部分）
    int osize, ocap;
    Interval* calendar;   // 日程安排列表
    int csize, ccap;
} MyCalendarTwo;

MyCalendarTwo* myCalendarTwoCreate() {
    MyCalendarTwo* obj = (MyCalendarTwo*)malloc(sizeof(MyCalendarTwo));
    obj->ocap = 16; obj->osize = 0;
    obj->overlaps = (Interval*)malloc(sizeof(Interval) * obj->ocap);
    obj->ccap = 16; obj->csize = 0;
    obj->calendar = (Interval*)malloc(sizeof(Interval) * obj->ccap);
    return obj;
}

bool myCalendarTwoBook(MyCalendarTwo* obj, int start, int end) {
    // 若与已有重叠区间冲突，说明会出现三重预订，拒绝
    for (int i = 0; i < obj->osize; i++) {
        int a = obj->overlaps[i].s, b = obj->overlaps[i].e;
        if (start < b && end > a) return false;
    }
    // 与现有日程冲突的重叠部分加入重叠列表
    for (int i = 0; i < obj->csize; i++) {
        int a = obj->calendar[i].s, b = obj->calendar[i].e;
        if (start < b && end > a) {
            if (obj->osize == obj->ocap) {
                obj->ocap *= 2;
                obj->overlaps = (Interval*)realloc(obj->overlaps, sizeof(Interval) * obj->ocap);
            }
            int ms = start > a ? start : a;     // max(start, a)
            int me = end < b ? end : b;         // min(end, b)
            obj->overlaps[obj->osize].s = ms;
            obj->overlaps[obj->osize].e = me;
            obj->osize++;
        }
    }
    // 添加新的日程安排
    if (obj->csize == obj->ccap) {
        obj->ccap *= 2;
        obj->calendar = (Interval*)realloc(obj->calendar, sizeof(Interval) * obj->ccap);
    }
    obj->calendar[obj->csize].s = start;
    obj->calendar[obj->csize].e = end;
    obj->csize++;
    return true;
}

void myCalendarTwoFree(MyCalendarTwo* obj) {
    free(obj->overlaps);
    free(obj->calendar);
    free(obj);
}
