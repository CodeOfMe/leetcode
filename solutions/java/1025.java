// 1025. Divisor Game
import java.util.*;
class Solution {
    // 判断 N 是否为偶数：偶数先手必胜，奇数必败。
    public boolean divisorGame(int N) {
        return N % 2 == 0;
    }
}
