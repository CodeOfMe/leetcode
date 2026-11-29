// 381. Insert Delete GetRandom O(1) - Duplicates allowed
import java.util.*;
class RandomizedCollection {
    // arr 存所有元素（含重复），pos 记录每个值对应的下标集合
    List<Integer> arr;
    Map<Integer, Set<Integer>> pos;

    public RandomizedCollection() {
        arr = new ArrayList<>();
        pos = new HashMap<>();
    }

    public boolean insert(int val) {
        boolean out = !pos.containsKey(val); // 插入前该值是否不存在
        arr.add(val);
        pos.computeIfAbsent(val, k -> new HashSet<>()).add(arr.size() - 1);
        return out;
    }

    public boolean remove(int val) {
        if (pos.containsKey(val)) {
            if (!arr.get(arr.size() - 1).equals(val)) {
                int y = arr.get(arr.size() - 1);
                int x = pos.get(val).iterator().next();
                pos.get(val).remove(x);
                pos.get(y).remove(arr.size() - 1);
                pos.get(y).add(x);
                arr.set(x, y);
            } else {
                pos.get(val).remove(arr.size() - 1);
            }
            arr.remove(arr.size() - 1);
            if (pos.get(val).isEmpty()) pos.remove(val);
            return true;
        }
        return false;
    }

    public int getRandom() {
        return arr.get((int) (Math.random() * arr.size()));
    }
}
