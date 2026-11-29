// 380. Insert Delete GetRandom O(1)
import java.util.*;
class RandomizedSet {
    // nums 存值，ind 记录值到下标；删除时用末尾元素覆盖目标
    List<Integer> nums;
    Map<Integer, Integer> ind;

    public RandomizedSet() {
        nums = new ArrayList<>();
        ind = new HashMap<>();
    }

    public boolean insert(int val) {
        if (ind.containsKey(val)) return false;
        nums.add(val);
        ind.put(val, nums.size() - 1);
        return true;
    }

    public boolean remove(int val) {
        if (!ind.containsKey(val)) return false;
        int i = ind.get(val), last = nums.get(nums.size() - 1);
        nums.set(i, last);
        ind.put(last, i);
        nums.remove(nums.size() - 1);
        ind.remove(val);
        return true;
    }

    public int getRandom() {
        return nums.get((int) (Math.random() * nums.size()));
    }
}
