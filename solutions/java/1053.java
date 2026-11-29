// 1053. Previous Permutation With One Swap
import java.util.*;

class Solution {
    // 从右往左扫描，维护 (值, 下标) 有序表。插入 (A[i], i) 后若前面有元素，
    // 其值必严格小于 A[i]（等值下标更大排后面），交换并结束。
    public int[] prevPermOpt1(int[] A) {
        List<int[]> pre = new ArrayList<>(); // 升序 (值, 下标)
        for (int i = A.length - 1; i >= 0; i--) {
            int[] p = {A[i], i};
            int pos = 0, hi = pre.size();
            while (pos < hi) { // 二分找插入位置
                int mid = (pos + hi) / 2;
                int[] e = pre.get(mid);
                if (e[0] < A[i] || (e[0] == A[i] && e[1] < i)) pos = mid + 1;
                else hi = mid;
            }
            pre.add(pos, p);
            if (pos > 0) {
                int j = pre.get(pos - 1)[1];
                int t = A[i]; A[i] = A[j]; A[j] = t;
                break;
            }
        }
        return A;
    }
}
