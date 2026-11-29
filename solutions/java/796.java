// 796. Rotate String
import java.util.*;
class Solution {
    public boolean rotateString(String s, String goal) {
        // 枚举所有旋转，只要存在某个旋转结果等于 goal 即为 true
        if (s.length() != goal.length()) return false;
        for (int i = 0; i < s.length(); i++) {
            if ((s.substring(i) + s.substring(0, i)).equals(goal)) return true;
        }
        return false;
    }
}
