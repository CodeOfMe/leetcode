// 1024. Video Stitching
#include "common.h"

// 按起始时间降序排序，起始时间相同则按结束时间升序排序。
static int cmpClips(const void* pa, const void* pb) {
    int* a = *(int**)pa;
    int* b = *(int**)pb;
    if (a[0] != b[0]) return (b[0] > a[0]) - (b[0] < a[0]);
    return (a[1] > b[1]) - (a[1] < b[1]);
}

// 贪心（跳跃游戏 II）：top 当栈顶指针，从数组尾部弹出即 python 的 pop()。
int videoStitching(int** clips, int clipsSize, int* clipsColSize, int T) {
    (void)clipsColSize;
    qsort(clips, clipsSize, sizeof(int*), cmpClips);

    int x = 0, cnt = 0, mx = 0;
    int top = clipsSize;
    // 当还有片段且当前时间未达目标时继续扩展覆盖区间
    while (top > 0 && clips[top - 1][0] <= x && x < T) {
        while (top > 0 && clips[top - 1][0] <= x) {
            top--;
            if (clips[top][1] > mx) mx = clips[top][1];
        }
        if (mx > x) {
            // 更新当前位置为最远播放位置
            x = mx;
            cnt += 1;
        }
    }
    return x >= T ? cnt : -1;
}
