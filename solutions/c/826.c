// 826. Most Profit Assigning Work
#include "common.h"

// 把 (difficulty, profit) 按难度排序，工人能力升序，双指针维护当前可得最大利润。
struct Job { int d; int p; };
static int cmp_job(const void* a, const void* b) {
    const struct Job* ja = (const struct Job*)a;
    const struct Job* jb = (const struct Job*)b;
    return ja->d - jb->d;
}
static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int maxProfitAssignment(int* difficulty, int difficultySize, int* profit, int profitSize, int* worker, int workerSize) {
    struct Job* jobs = (struct Job*)malloc(sizeof(struct Job) * difficultySize);
    for (int i = 0; i < difficultySize; i++) { jobs[i].d = difficulty[i]; jobs[i].p = profit[i]; }
    qsort(jobs, difficultySize, sizeof(struct Job), cmp_job);
    // 复制 worker 再排序，避免修改入参
    int* w = (int*)malloc(sizeof(int) * workerSize);
    for (int i = 0; i < workerSize; i++) w[i] = worker[i];
    qsort(w, workerSize, sizeof(int), cmp_int);

    int res = 0, i = 0, maxp = 0;
    for (int k = 0; k < workerSize; k++) {
        while (i < difficultySize && w[k] >= jobs[i].d) {
            if (jobs[i].p > maxp) maxp = jobs[i].p;
            i++;
        }
        res += maxp;
    }
    free(jobs);
    free(w);
    return res;
}
