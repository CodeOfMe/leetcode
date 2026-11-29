// 556. Next Greater Element III
import java.util.*;
class Solution {
    // 用十进制各位数字做下一个排列：找到可交换位置后排序后缀，得到更大的数
    public int nextGreaterElement(int n) {
        char[] arr = String.valueOf(n).toCharArray(); // 将整数转换为字符数组
        int len = arr.length;
        // 从右向左遍历，找到第一个满足 arr[l] < arr[r] 的位置 l
        for (int l = len - 2; l >= 0; l--) {
            int r = len - 1;
            while (l < r && arr[r] <= arr[l]) r--; // 右边不大于左边的就左移 r
            if (l != r) {
                // 交换 l 与 r，并对 l 之后的部分升序排序
                char tmp = arr[l]; arr[l] = arr[r]; arr[r] = tmp;
                Arrays.sort(arr, l + 1, len);
                // 转回整数并检查 32 位溢出
                long num = Long.parseLong(new String(arr));
                if (num >= Integer.MIN_VALUE && num <= Integer.MAX_VALUE) return (int) num;
                return -1;
            }
        }
        return -1; // 没有更大的数
    }
}
