// 771. Jewels and Stones
import java.util.*;
class Solution {
    public int numJewelsInStones(String jewels, String stones) {
        Set<Character> sj = new HashSet<>();
        for (char c : jewels.toCharArray()) sj.add(c);
        int cnt = 0;
        for (char s : stones.toCharArray()) {
            if (sj.contains(s)) cnt++;
        }
        return cnt;
    }
}
