// 1074. Number of Submatrices That Sum to Target
import java.util.*;
class Solution {
    public int numSubmatrixSumTarget(int[][] matrix, int target) {
        int m = matrix.length, n = matrix[0].length;

        // 对每一行进行前缀和优化
        for (int[] row : matrix)
            for (int i = 1; i < n; i++)
                row[i] += row[i - 1];

        int res = 0;
        // 遍历所有可能的子矩阵列范围
        for (int left = 0; left < n; left++) {
            for (int right = left; right < n; right++) {
                Map<Integer, Integer> c = new HashMap<>(); // 哈希表记录前缀和出现的次数
                c.put(0, 1);
                int cur = 0; // 当前子矩阵的累计和

                // 遍历所有行
                for (int[] row : matrix) {
                    // 计算当前子矩形单行的和
                    cur += row[right] - (left > 0 ? row[left - 1] : 0);
                    // 利用哈希表快速查找是否存在满足条件的前缀和
                    res += c.getOrDefault(cur - target, 0);
                    c.merge(cur, 1, Integer::sum); // 更新哈希表
                }
            }
        }
        return res;
    }
}
