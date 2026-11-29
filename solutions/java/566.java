// 566. Reshape the Matrix
import java.util.*;
class Solution {
    // 展平后按 r*c 重组；若元素总数不符则返回原矩阵
    public List<List<Integer>> matrixReshape(int[][] nums, int r, int c) {
        int m = nums.length, n = nums[0].length;
        // 展平为一维
        List<Integer> flat = new ArrayList<>();
        for (int[] row : nums) for (int x : row) flat.add(x);
        // 元素总数不符，返回原矩阵
        if (r * c != flat.size()) {
            List<List<Integer>> orig = new ArrayList<>();
            for (int[] row : nums) {
                List<Integer> line = new ArrayList<>();
                for (int x : row) line.add(x);
                orig.add(line);
            }
            return orig;
        }
        // 按要求分割重组为 r 行 c 列
        List<List<Integer>> out = new ArrayList<>();
        for (int i = 0; i < r; i++) {
            List<Integer> line = new ArrayList<>();
            for (int j = 0; j < c; j++) line.add(flat.get(c * i + j));
            out.add(line);
        }
        return out;
    }
}
