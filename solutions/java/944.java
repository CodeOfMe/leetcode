// 944. Delete Columns to Sort
import java.util.*;
class Solution {
    // 统计所有列中存在非递增情况的列数，即需要删除的最小列数
    public int minDeletionSize(String[] A) {
        int cols = A[0].length();
        int count = 0;
        for (int j = 0; j < cols; j++) {
            for (int i = 1; i < A.length; i++) {
                if (A[i].charAt(j) < A[i - 1].charAt(j)) { count++; break; }
            }
        }
        return count;
    }
}
