// 657. Robot Return to Origin
import java.util.*;
class Solution {
    // 统计四个方向的位移，最终回到原点即返回 true
    public boolean judgeCircle(String moves) {
        int x = 0, y = 0;
        for (char c : moves.toCharArray()) {
            if (c == 'R') x++;
            else if (c == 'L') x--;
            else if (c == 'U') y++;
            else if (c == 'D') y--;
        }
        return x == 0 && y == 0;
    }
}
