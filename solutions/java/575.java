// 575. Distribute Candies
import java.util.*;

class Solution {
    public int distributeCandies(int[] candyType) {
        // 计算唯一糖果种类数
        Set<Integer> uniq = new HashSet<>();
        for (int c : candyType) uniq.add(c);

        // 种类数不超过一半就全拿，否则最多只能拿一半
        int half = candyType.length / 2;
        return uniq.size() <= half ? uniq.size() : half;
    }
}
