// 457. Circular Array Loop
import java.util.*;

class Solution {
    // 忠实还原 Python 的"三遍集合传播"思路。
    // loops[mode][i] 是下标集合，mode=0 正方向、mode=1 负方向。
    // 三遍后若某 i 属于 loops[mode][i] 且不是自环(i != (i+num)%n)，则存在环。
    public boolean circularArrayLoop(int[] nums) {
        int n = nums.length;
        List<Set<Integer>>[] loops = new List[2];
        loops[0] = new ArrayList<>();
        loops[1] = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            loops[0].add(new HashSet<>());
            loops[1].add(new HashSet<>());
        }
        for (int loop = 0; loop < 3; loop++) {
            for (int i = 0; i < n; i++) {
                int num = nums[i];
                int mode = num > 0 ? 0 : 1;
                int dest = (((i + num) % n) + n) % n; // 对齐 Python 非负取模
                if (loop == 2 && loops[mode].get(i).contains(i) && i != dest) {
                    return true;
                }
                Set<Integer> src = loops[mode].get(i);
                if (src.isEmpty()) {
                    loops[mode].get(dest).add(i);
                } else {
                    loops[mode].get(dest).addAll(src); // 快照合并
                }
            }
        }
        return false;
    }
}
