// 239. Sliding Window Maximum
#include "common.h"

// 忠实还原 Python：最大堆 + 计数表（懒删除）。堆里存的值可能已离开窗口，
// 靠 cnt 判断堆顶是否仍有效，无效则弹出。

// ---- 小整数哈希表（开放寻址线性探测），key 为数值，val 为出现次数 ----
#define HSZ 65536
static int h_key[HSZ], h_cnt[HSZ], h_used[HSZ];
static unsigned long hhash(int k) { return ((unsigned long)(k + 1000000007LL)) % HSZ; }

static int* hslot(int k, int create) {
    unsigned long p = hhash(k);
    while (h_used[p]) {
        if (h_key[p] == k) return &h_cnt[p];
        p = (p + 1) % HSZ;
    }
    if (!create) return NULL;
    h_used[p] = 1; h_key[p] = k; h_cnt[p] = 0;
    return &h_cnt[p];
}

// ---- 最大堆 ----
static int heap[65536];
static int hsize;
static void hpush(int v) {
    int i = hsize++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] >= v) break;
        heap[i] = heap[parent]; i = parent;
    }
    heap[i] = v;
}
static int hpop(void) {
    int top = heap[0], last = heap[--hsize], i = 0;
    if (hsize) {
        while (1) {
            int l = 2 * i + 1, r = l + 1, big = i;
            if (l < hsize && heap[l] > heap[big]) big = l;
            if (r < hsize && heap[r] > heap[big]) big = r;
            if (big == i) break;
            heap[i] = heap[big]; i = big;
        }
        heap[i] = last;
    }
    return top;
}

int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    hsize = 0;
    memset(h_used, 0, sizeof(h_used));

    int* res = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    *returnSize = 0;
    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        hpush(num);
        (*hslot(num, 1))++;

        while (!*hslot(heap[0], 0)) hpop();  // 清掉离开窗口的堆顶

        if (i >= k - 1) {
            res[(*returnSize)++] = heap[0];
            (*hslot(nums[i - k + 1], 1))--;  // 滑出最左元素
        }
    }
    return res;
}
