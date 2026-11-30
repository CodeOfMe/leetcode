// 810. Chalkboard Xor Game
import java.util.*;
class Solution {
    public boolean xorGame(int[] nums) {
        int xr = 0;
        for (int i : nums) xr ^= i;
        return xr == 0 || nums.length % 2 == 0;
    }
}
