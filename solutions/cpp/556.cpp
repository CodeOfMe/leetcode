// 556. Next Greater Element III
#include "common.h"
class Solution {
public:
    // 用十进制各位数字做下一个排列：找到可交换位置后排序后缀，得到更大的数
    int nextGreaterElement(int n) {
        string arr = to_string(n);  // 将整数转换为字符序列
        int len = arr.size();
        // 从右向左遍历，找到第一个满足 arr[l] < arr[r] 的位置 l
        for (int l = len - 2; l >= 0; l--) {
            int r = len - 1;
            while (l < r && arr[r] <= arr[l]) r--;  // 右边不大于左边的就左移 r
            if (l != r) {
                // 交换 l 与 r，并对 l 之后的部分升序排序
                swap(arr[l], arr[r]);
                sort(arr.begin() + l + 1, arr.end());
                // 转回整数并检查 32 位溢出
                long long num = stoll(arr);
                if (num >= INT_MIN && num <= INT_MAX) return (int)num;
                return -1;
            }
        }
        return -1;  // 没有更大的数
    }
};
