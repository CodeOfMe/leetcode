// 1103. Distribute Candies Among People
import java.util.*;
class Solution {
    public List<Integer> distributeCandies(int candies, int num_people) {
        // 每个小孩的糖果数
        int[] res = new int[num_people];
        int i = 0;
        // 还有剩余糖果就继续发
        while (candies > 0) {
            // 当前这轮最多能拿 i+1 颗，不足则全拿走
            int give = Math.min(candies, i + 1);
            res[i % num_people] += give;
            candies -= give;
            i++;
        }
        List<Integer> ans = new ArrayList<>();
        for (int x : res) ans.add(x);
        return ans;
    }
}
