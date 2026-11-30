// 768. Max Chunks To Make Sorted II
import java.util.*;

class Solution {
    // 忠实还原 Python 思路（原 py 里 check 数组未声明，这里补上）：
    // check[i][0] = 以 i 结尾的前缀最大值；check[i][1] = 以 i 之后开始的子数组最小值（不含 arr[i]）。
    // 当 check[i][0] <= check[i][1] 时，i 处可以切一刀，统计可分块数。
    public int maxChunksToSorted(int[] arr) {
        int n = arr.length;
        int[] preMax = new int[n];
        int[] sufMin = new int[n];

        int mx = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i] > mx) mx = arr[i];
            preMax[i] = mx; // 以 i 结尾的子数组最大值
        }

        int mn = 1000000000;
        for (int i = n - 1; i >= 0; i--) {
            sufMin[i] = mn; // 以 i 之后开始的子数组最小值（不含 arr[i]）
            if (arr[i] < mn) mn = arr[i];
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (preMax[i] <= sufMin[i]) res += 1;
        }
        return res;
    }
}
