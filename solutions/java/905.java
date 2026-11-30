// 905. Sort Array By Parity
import java.util.*;
class Solution {
    // 先放所有偶数，再放所有奇数，返回新数组。
    public int[] sortArrayByParity(int[] A) {
        int[] res = new int[A.length];
        int k = 0;
        for (int a : A) if (a % 2 == 0) res[k++] = a;   // 偶数在前
        for (int a : A) if (a % 2 != 0) res[k++] = a;   // 奇数在后
        return res;
    }
}
