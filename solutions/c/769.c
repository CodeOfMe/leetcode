// 769. Max Chunks To Make Sorted
#include "common.h"

// 思路：
//   - 遍历数组，维护已遍历最大值 max_seen 和已遍历元素数 total_seen。
//   - 当 max_seen == total_seen - 1 时，说明左侧这些数正好是 0..max_seen，
//     可以独立切成一个有序块，计数加一。
int maxChunksToSorted(int* arr, int arrSize) {
    int max_seen = 0, total_seen = 0, res_count = 0;
    for (int i = 0; i < arrSize; i++) {
        int num = arr[i];
        if (num > max_seen) max_seen = num;   // 更新已遍历中的最大值
        total_seen += 1;                       // 已遍历元素计数
        if (max_seen == total_seen - 1)        // 可以分割一个有序块
            res_count += 1;
    }
    return res_count;                          // 可分块的数量
}
