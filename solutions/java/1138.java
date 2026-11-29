// 1138. Alphabet Board Path
import java.util.*;
class Solution {
    public String alphabetBoardPath(String target) {
        int x = 0, y = 0; // 当前位置坐标
        StringBuilder res = new StringBuilder();
        for (char c : target.toCharArray()) {
            int idx = c - 'a';
            int xx = idx / 5, yy = idx % 5; // 目标坐标
            // 先左/上再下/右，避免 'z' 处越界
            if (yy < y) res.append("L".repeat(y - yy)); // 左移
            if (xx > x) res.append("D".repeat(xx - x)); // 下移
            if (xx < x) res.append("U".repeat(x - xx)); // 上移
            if (yy > y) res.append("R".repeat(yy - y)); // 右移
            res.append('!'); // 到达目标
            x = xx; y = yy;
        }
        return res.toString();
    }
}
