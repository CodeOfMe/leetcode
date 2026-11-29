// 781. Rabbits in Forest
import java.util.*;
class Solution {
    // 统计每种回答 ans 当前已计数的人数 dic[ans]。
    // 若 ans 没出现过，或当前组已计数人数 > ans（装不下 ans+1 人），
    // 则新开一组，结果加上 ans+1；否则当前组计数加一。
    public int numRabbits(int[] answers) {
        Map<Integer, Integer> dic = new HashMap<>();
        int res = 0;
        for (int ans : answers) {
            if (!dic.containsKey(ans) || dic.get(ans) > ans) {
                dic.put(ans, 1);
                res += ans + 1;
            } else {
                dic.put(ans, dic.get(ans) + 1);
            }
        }
        return res;
    }
}
