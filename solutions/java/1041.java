// 1041. Robot Bounded In Circle
import java.util.*;

class Solution {
    // 模拟四遍指令集，初始朝北，回到原点则有界
    public boolean isRobotBounded(String instructions) {
        int x = 0, y = 0, dx = 0, dy = 1;
        for (int t = 0; t < 4; t++) {
            for (char ins : instructions.toCharArray()) {
                if (ins == 'G') { x += dx; y += dy; }
                else if (ins == 'L') { int ndx = -dy; dy = dx; dx = ndx; }
                else { int ndx = dy; dy = -dx; dx = ndx; }
            }
        }
        return x == 0 && y == 0;
    }
}
