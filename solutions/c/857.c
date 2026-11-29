// 857. Minimum Cost to Hire K Workers
#include "common.h"

// 按工资/质量比值排序，维护大小为 K 的最大质量堆（用大顶堆保存质量）
typedef struct { double ratio; int q; int w; } Worker857;

static int cmpWorker(const void* a, const void* b) {
    double x = ((const Worker857*)a)->ratio, y = ((const Worker857*)b)->ratio;
    return x < y ? -1 : (x > y ? 1 : 0);
}

// 简单的大顶堆（按 int 质量）
static void siftUp(int* h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] >= h[i]) break;
        int t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}
static void siftDown(int* h, int n) {
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < n && h[l] > h[m]) m = l;
        if (r < n && h[r] > h[m]) m = r;
        if (m == i) break;
        int t = h[m]; h[m] = h[i]; h[i] = t;
        i = m;
    }
}

double mincostToHireWorkers(int* quality, int qualitySize, int* wage, int wageSize, int k) {
    int n = qualitySize;
    Worker857* workers = (Worker857*)malloc(sizeof(Worker857) * n);
    for (int i = 0; i < n; i++) {
        workers[i].ratio = (double)wage[i] / quality[i];
        workers[i].q = quality[i];
        workers[i].w = wage[i];
    }
    qsort(workers, n, sizeof(Worker857), cmpWorker);

    int* heap = (int*)malloc(sizeof(int) * n);
    int hsize = 0;
    long long sumq = 0;
    double res = 1e18;   // 对应 float("inf")
    for (int i = 0; i < n; i++) {
        double ratio = workers[i].ratio;
        int q = workers[i].q;
        heap[hsize] = q;
        siftUp(heap, hsize);
        hsize++;
        sumq += q;

        if (hsize > k) {           // 弹出质量最大的工人
            sumq -= heap[0];
            hsize--;
            heap[0] = heap[hsize];
            siftDown(heap, hsize);
        }
        if (hsize == k) {          // 恰好 K 人时更新最小成本
            double cand = ratio * (double)sumq;
            if (cand < res) res = cand;
        }
    }
    free(workers); free(heap);
    return res;
}
