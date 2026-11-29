// 6. Zigzag Conversion
import java.util.*;
class Solution {
    public String convert(String s, int numRows) {
        int n = s.length();
        // 如果行数为 1 或大于等于字符串长度，则直接返回原字符串
        if (numRows == 1 || numRows >= n) return s;

        StringBuilder[] res = new StringBuilder[numRows]; // res[r] 保存第 r 行的字符
        for (int r = 0; r < numRows; r++) res[r] = new StringBuilder();

        int row = 0, direction = -1; // 行索引与方向
        for (int i = 0; i < n; i++) {
            res[row].append(s.charAt(i)); // 将当前字符添加到对应行
            if (row == 0 || row == numRows - 1) direction *= -1; // 到达顶/底行时反向
            row += direction;
        }

        StringBuilder out = new StringBuilder();
        for (StringBuilder t : res) out.append(t); // 将各行拼接成一个完整字符串
        return out.toString();
    }
}
