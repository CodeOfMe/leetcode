// 881. Boats to Rescue People
import java.util.*;
class Solution {
    public int numRescueBoats(int[] people, int limit) {
        // 排序后双指针配对
        Arrays.sort(people);
        int l = 0, r = people.length - 1, cnt = 0;
        while (l <= r) {
            if (l != r && people[l] + people[r] > limit) {
                // 最轻与最重超限，重的单独一艘
                r--;
            } else {
                l++;
                r--;
            }
            cnt++;
        }
        return cnt;
    }
}
