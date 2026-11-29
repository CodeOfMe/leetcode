// 556. Next Greater Element III
#include "common.h"

// 用十进制各位数字做下一个排列：找到可交换位置后排序后缀，得到更大的数
int nextGreaterElement(int n) {
    // 将整数转换为字符数组
    char arr[16];
    int len = sprintf(arr, "%d", n);
    // 从右向左遍历，找到第一个满足 arr[l] < arr[r] 的位置 l
    for (int l = len - 2; l >= 0; l--) {
        int r = len - 1;
        while (l < r && arr[r] <= arr[l]) r--;  // 右边不大于左边的就左移 r
        if (l != r) {
            // 交换 l 与 r，并对 l 之后的部分升序排序
            char tmp = arr[l]; arr[l] = arr[r]; arr[r] = tmp;
            for (int i = l + 1; i < len; i++)
                for (int j = i + 1; j < len; j++)
                    if (arr[j] < arr[i]) { char t = arr[i]; arr[i] = arr[j]; arr[j] = t; }
            // 转回整数并检查 32 位溢出
            long long num = strtoll(arr, NULL, 10);
            if (num >= -2147483648LL && num <= 2147483647LL) return (int)num;
            return -1;
        }
    }
    return -1;  // 没有更大的数
}
