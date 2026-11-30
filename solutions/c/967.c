// 967. 连续差相同的数字 (Numbers With Same Consecutive Differences)
#include "common.h"

// 若 val 不在 arr 中则追加，返回新长度
static int add_unique(int* arr, int size, int val) {
    for (int i = 0; i < size; i++) if (arr[i] == val) return size;
    arr[size] = val;
    return size + 1;
}

int* numsSameConsecDiff(int n, int k, int* returnSize) {
    int* q = (int*)malloc(sizeof(int) * 4096);
    int qsize = 0;
    for (int i = 0; i < 10; i++) q[qsize++] = i; // 初始集合 0..9

    for (int step = 0; step < n - 1; step++) { // 遍历 N-1 次构造长度为 N 的数
        int* nw = (int*)malloc(sizeof(int) * 8192);
        int nwsize = 0;
        for (int i = 0; i < qsize; i++) {
            int num = q[i];
            int last = num % 10;
            if (num && 0 <= last + k && last + k <= 9)
                nwsize = add_unique(nw, nwsize, num * 10 + last + k);
            if (num && 0 <= last - k && last - k <= 9)
                nwsize = add_unique(nw, nwsize, num * 10 + last - k);
        }
        free(q);
        q = nw; qsize = nwsize;
    }
    *returnSize = qsize;
    return q;
}
