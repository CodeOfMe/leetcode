// 955. Delete Columns to Make Sorted II
import java.util.*;
class Solution {
    public int minDeletionSize(String[] A) {
        // 忠实还原 Python：cur 恒为等值，列需删除当且仅当该列自上而下非降被破坏
        int m = A[0].length();
        int res = 0;
        for (int c = 0; c < m; c++) {
            for (int i = 0; i + 1 < A.length; i++) {
                if (A[i].charAt(c) > A[i + 1].charAt(c)) { res++; break; } // 该列破坏有序
            }
        }
        return res;
    }
}
