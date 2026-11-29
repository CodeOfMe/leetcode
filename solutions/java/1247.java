// 1247. Minimum Swaps to Make Strings Equal
import java.util.*;
class Solution {
    // 统计错位对 xy 与 yx；同向两两配对各 1 次，剩余异向一对需 2 次
    public int minimumSwap(String s1, String s2) {
        int xy = 0, yx = 0;
        for (int i = 0; i < s1.length(); i++) {
            if (s1.charAt(i) == 'x' && s2.charAt(i) == 'y') xy++;
            else if (s1.charAt(i) == 'y' && s2.charAt(i) == 'x') yx++;
        }
        if (xy % 2 != yx % 2) return -1;
        return (xy + yx) / 2 + (xy % 2) * 2;
    }
}
