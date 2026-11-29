// 149. Max Points on a Line
import java.util.*;

class Solution {
    // 计算两点之间的斜率，或者判断为垂直线
    public int maxPoints(int[][] points) {
        Map<Double, Integer> m = new HashMap<>();  // 存储斜率的字典
        Set<String> roots = new HashSet<>();  // 已访问点集
        int res = 0;

        for (int i = 0; i < points.length; i++) {  // 遍历每个点p1
            int[] p1 = points[i];
            String key1 = p1[0] + "," + p1[1];
            if (!roots.contains(key1)) {  // 如果该点未被访问过
                roots.add(key1);  // 标记为已访问
                m.clear();  // 清空字典，重新计算斜率
                int dup = 0, path = 0;  // 重复点数和路径最大长度

                for (int j = 0; j < points.length; j++) {  // 遍历每个点p2
                    if (i != j) {  // 确保不与自身比较
                        int[] p2 = points[j];
                        double cur;
                        if (p1[0] - p2[0] == 0) {  // 除零
                            if (p1[1] == p2[1]) {  // 纵坐标相同，重复点
                                dup++;
                                continue;
                            } else {
                                cur = Double.NaN;  // 垂直线标记 (NaN 唯一标识)
                            }
                        } else {
                            cur = (p1[1] - p2[1]) * 100.0 / (p1[0] - p2[0]);  // 斜率，乘100
                        }

                        int v = m.getOrDefault(cur, 0) + 1;  // 更新斜率计数
                        m.put(cur, v);
                        if (v > path) {  // 更新路径最大长度
                            path = v;
                        }
                    }
                }

                // 计算当前路径下的最大点数，并更新全局结果
                if (path + dup + 1 > res) {
                    res = path + dup + 1;
                }
            }
        }

        return res;
    }
}
