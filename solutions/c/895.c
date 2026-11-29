// 895. Maximum Frequency Stack
#include "common.h"

// freq[x] 记录 x 当前出现频率，stacks[f] 是频率为 f 的元素的栈
#define FS_MAXV 20000
typedef struct {
    int* freq;
    int** stacks;
    int* ssize;
    int maxFreq;
} FreqStack;

FreqStack* freqStackCreate() {
    FreqStack* fs = (FreqStack*)malloc(sizeof(FreqStack));
    fs->freq = (int*)calloc(FS_MAXV, sizeof(int));
    fs->stacks = (int**)calloc(FS_MAXV, sizeof(int*));
    fs->ssize = (int*)calloc(FS_MAXV, sizeof(int));
    fs->maxFreq = 0;
    return fs;
}

void freqStackPush(FreqStack* obj, int x) {
    int f = ++(obj->freq[x]);                           // freq[x] += 1
    if (f > obj->maxFreq) obj->maxFreq = f;             // 更新最大频率
    obj->stacks[f] = (int*)realloc(obj->stacks[f], sizeof(int) * (obj->ssize[f] + 1));
    obj->stacks[f][obj->ssize[f]++] = x;               // stacks[f].append(x)
}

int freqStackPop(FreqStack* obj) {
    int f = obj->maxFreq;
    int num = obj->stacks[f][--(obj->ssize[f])];        // 弹出最大频率栈顶
    obj->freq[num]--;
    if (obj->ssize[f] == 0) obj->maxFreq--;            // 该频率栈空则降频
    return num;
}

void freqStackFree(FreqStack* obj) {
    for (int i = 0; i < FS_MAXV; i++) if (obj->stacks[i]) free(obj->stacks[i]);
    free(obj->freq); free(obj->stacks); free(obj->ssize); free(obj);
}
