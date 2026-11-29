// 621. Task Scheduler
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    return (*(int*)a) - (*(int*)b);
}

static int cmp_char(const void* a, const void* b) {
    return (*(char*)a) - (*(char*)b);
}

int leastInterval(char* tasks, int tasksSize, int n) {
    // 统计每个任务出现的次数：复制并排序任务字符，再计数得到各任务频率
    int* freq = (int*)malloc(sizeof(int) * tasksSize);
    int fcnt = 0;
    char* sorted = (char*)malloc(tasksSize);
    for (int i = 0; i < tasksSize; i++) sorted[i] = tasks[i];
    qsort(sorted, tasksSize, sizeof(char), cmp_char);
    for (int i = 0; i < tasksSize;) {
        int j = i;
        while (j < tasksSize && sorted[j] == sorted[i]) j++;
        freq[fcnt++] = j - i;
        i = j;
    }
    free(sorted);
    // 统计每个任务出现的次数并排序
    qsort(freq, fcnt, sizeof(int), cmp_int);

    // 计算最大频率的任务的数量，并计算初始空闲槽数
    int idles = (freq[fcnt - 1] - 1) * n;

    // 减去最小间隔中可以利用的最大空闲时间
    for (int i = 0; i < fcnt - 1; i++) {
        int m = freq[i] < (freq[fcnt - 1] - 1) ? freq[i] : (freq[fcnt - 1] - 1);
        idles -= m;
    }

    // 返回需要的空闲时间单位数量，考虑边界情况
    int res = (idles > 0) ? (idles + tasksSize) : tasksSize;
    free(freq);
    return res;
}
