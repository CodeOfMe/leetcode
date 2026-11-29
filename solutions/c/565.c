// 565. Array Nesting
#include "common.h"

// 沿 nums[i] 跳转构成若干环，返回最长环的长度
// visited 标记已处理过的下标，避免重复走同一个环
int arrayNesting(int* nums, int numsSize) {
    char* visited = (char*)calloc(numsSize, 1);
    int best = 0;
    for (int i = 0; i < numsSize; i++) {
        if (visited[i]) continue;  // 该下标已属于某个处理过的环
        int start = i;
        int j = i;
        int len = 1;               // 环的第一个节点计数为 1
        visited[j] = 1;
        while (nums[i] != start) { // 未回到起点就继续
            len++;                 // 增加当前环长度
            i = nums[i];           // 跳到下一个位置
            visited[i] = 1;        // 标记新节点已访问
        }
        if (len > best) best = len;
    }
    free(visited);
    return best;  // 所有环的最大长度
}
