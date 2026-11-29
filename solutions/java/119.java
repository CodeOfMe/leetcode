// 119. Pascal's Triangle II
import java.util.*;

class Solution {
    // 返回杨辉三角的第 rowIndex 行（滚动一维数组迭代）
    public List<Integer> getRow(int rowIndex) {
        List<Integer> row = new ArrayList<>();
        row.add(1);                          // 初始行 [1]
        // 自上一层滚动生成到第 rowIndex 层
        for (int r = 1; r <= rowIndex; r++) {
            // 从右往左更新，避免覆盖
            for (int i = r - 1; i >= 1; i--)
                row.set(i, row.get(i - 1) + row.get(i));
            row.add(1);                      // 新行末元素为 1
        }
        return row;
    }
}
