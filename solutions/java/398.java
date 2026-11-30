// 398. Random Pick Index
import java.util.*;

class RandomPickIndex {
    // 用字典存储每个数字及其出现过的下标集合；pick 时从目标值的下标集合里随机取一个
    Map<Integer, List<Integer>> indexes;

    public RandomPickIndex(int[] nums) {
        indexes = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            indexes.computeIfAbsent(nums[i], k -> new ArrayList<>()).add(i);
        }
    }

    public int pick(int target) {
        List<Integer> v = indexes.get(target);
        return v.get((int) (Math.random() * v.size()));
    }
}
