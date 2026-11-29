// 855. Exam Room
#include "common.h"

// 用有序数组维护已占座位（保持升序），seat 时线性扫描找最大间隔位置
typedef struct {
    int* seated;
    int size, cap, n;
} ExamRoom;

ExamRoom* examRoomCreate(int n) {
    ExamRoom* obj = (ExamRoom*)malloc(sizeof(ExamRoom));
    obj->cap = 16;
    obj->size = 0;
    obj->seated = (int*)malloc(sizeof(int) * obj->cap);
    obj->n = n - 1;
    return obj;
}

static void insertSorted(ExamRoom* obj, int v) {
    if (obj->size == obj->cap) {
        obj->cap *= 2;
        obj->seated = (int*)realloc(obj->seated, sizeof(int) * obj->cap);
    }
    int pos = obj->size;
    while (pos > 0 && obj->seated[pos - 1] > v) {
        obj->seated[pos] = obj->seated[pos - 1];
        pos--;
    }
    obj->seated[pos] = v;
    obj->size++;
}

int examRoomSeat(ExamRoom* obj) {
    if (obj->size == 0) {
        insertSorted(obj, 0);
        return 0;
    }

    int mx = 0, ind = 0;
    // 遍历相邻已占座位，找中间空位的最大距离
    for (int i = 1; i < obj->size; i++) {
        int l = obj->seated[i - 1], r = obj->seated[i];
        if ((r - l) / 2 > mx) {
            mx = (r - l) / 2;
            ind = l + mx;
        }
    }
    // 检查右端空位
    if (obj->seated[obj->size - 1] != obj->n && obj->n - obj->seated[obj->size - 1] > mx) {
        mx = obj->n - obj->seated[obj->size - 1];
        ind = obj->n;
    }
    // 检查左端空位
    if (obj->seated[0] >= mx) {
        mx = obj->seated[0];
        ind = 0;
    }
    (void)mx;
    insertSorted(obj, ind);
    return ind;
}

void examRoomLeave(ExamRoom* obj, int p) {
    for (int i = 0; i < obj->size; i++) {
        if (obj->seated[i] == p) {
            for (int j = i; j < obj->size - 1; j++) obj->seated[j] = obj->seated[j + 1];
            obj->size--;
            return;
        }
    }
}

void examRoomFree(ExamRoom* obj) {
    free(obj->seated);
    free(obj);
}
