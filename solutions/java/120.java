// 120. Triangle
import java.util.*;

class Solution {
    // 自顶向下逐层累加，每个位置取上一层左/右较小者，返回底行最小值
    public int minimumTotal(List<List<Integer>> triangle) {
        List<Integer> prev = null;           // 上一层（已就地累加后的）
        for (List<Integer> tri : triangle) {
            if (prev != null) {
                for (int i = 0; i < tri.size(); i++) {
                    if (i >= prev.size()) {
                        // 落在上一层右侧之外，只能从左上累加
                        tri.set(i, tri.get(i) + prev.get(i - 1));
                    } else if (i == 0) {
                        // 首元素只能累加上一层首元素
                        tri.set(i, tri.get(i) + prev.get(0));
                    } else {
                        // 取上一层左、右较小者累加
                        tri.set(i, tri.get(i) + Math.min(prev.get(i - 1), prev.get(i)));
                    }
                }
            }
            prev = tri;                      // 更新前一层
        }
        List<Integer> last = triangle.get(triangle.size() - 1);
        int m = last.get(0);
        for (int v : last) if (v < m) m = v;
        return m;
    }
}
