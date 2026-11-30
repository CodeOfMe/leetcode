// 292. Nim Game
import java.util.*;
class Solution {
    public boolean canWinNim(int n) {
        // 只要 n 不是 4 的倍数先手就能赢
        return n % 4 != 0;
    }
}
