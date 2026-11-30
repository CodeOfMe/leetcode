// 945. Minimum Increment to Make Array Unique
import java.util.*;
class Solution {
    // 算法思路：用最小堆按升序处理每个数；used 记录已占用的数；
    // empty 是 [0,80000) 中未被原始数组占用的数（降序存放，末尾即最小可用空位）。
    // 弹出 num 时若未占用则标记；否则从 empty 末尾找一个 >= num 的空位填补，累加移动次数。
    public int minIncrementForUnique(int[] A) {
        if (A.length == 0) return 0;
        final int MAXV = 80000;
        Set<Integer> st = new HashSet<>();
        for (int v : A) st.add(v);
        Set<Integer> used = new HashSet<>();
        PriorityQueue<Integer> heap = new PriorityQueue<>();
        for (int v : A) heap.add(v);
        List<Integer> empty = new ArrayList<>();
        for (int i = 0; i < MAXV; i++) if (!st.contains(i)) empty.add(i);
        Collections.reverse(empty); // 降序，末尾为最小可用空位
        int move = 0;
        while (!heap.isEmpty()) {
            int num = heap.poll();
            if (!used.contains(num)) {
                used.add(num);
            } else {
                while (!empty.isEmpty() && empty.get(empty.size() - 1) < num)
                    empty.remove(empty.size() - 1);
                int slot = empty.get(empty.size() - 1);
                move += slot - num;
                heap.add(slot);
                empty.remove(empty.size() - 1);
            }
        }
        return move;
    }
}
