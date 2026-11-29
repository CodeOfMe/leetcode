// 118. Pascal's Triangle
import java.util.*;

class Solution {
    // 生成杨辉三角的前 numRows 行
    public List<List<Integer>> generate(int numRows) {
        List<List<Integer>> res = new ArrayList<>();
        if (numRows <= 0) return res;        // 非正返回空
        res.add(new ArrayList<>(Arrays.asList(1))); // 首行 [1]
        for (int r = 1; r < numRows; r++) {
            List<Integer> prev = res.get(r - 1);
            List<Integer> row = new ArrayList<>();
            row.add(1);                      // 首元素固定 1
            // 中间元素为上一行相邻两元素之和
            for (int i = 1; i < r; i++)
                row.add(prev.get(i - 1) + prev.get(i));
            row.add(1);                      // 末元素固定 1
            res.add(row);
        }
        return res;
    }
}
