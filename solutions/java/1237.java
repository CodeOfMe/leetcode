// 1237. Find Positive Integer Solution for a Given Equation
import java.util.*;

// LeetCode 会提供 CustomFunction；这里给出最小自洽定义以便单文件编译
interface CustomFunction {
    int f(int x, int y);
}

class Solution {
    public List<List<Integer>> getSquare(CustomFunction customfunction, int z) {
        List<List<Integer>> out = new ArrayList<>();
        // 忠实还原 Python 的暴力枚举：对所有 (i, j) 1..z 检查 f(i, j) == z
        for (int i = 1; i <= z; i++)
            for (int j = 1; j <= z; j++)
                if (customfunction.f(i, j) == z)
                    out.add(Arrays.asList(i, j));
        return out;
    }
}
