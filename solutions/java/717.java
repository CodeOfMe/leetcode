// 717. 1-bit and 0-bit Characters
import java.util.*;
class Solution {
    // 忠实还原 Python：逐位解析整串后列表被清空，因此始终返回 true
    public boolean isOneBitCharacter(int[] bits) {
        int i = 0;
        while (i < bits.length) {
            if (bits[i] == 1) i += 2;
            else i += 1;
        }
        // Python 里 while bits 弹空后走 else 分支返回 True
        return true;
    }
}
