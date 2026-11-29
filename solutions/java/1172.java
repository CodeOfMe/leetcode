// 1172. Dinner Plate Stacks
import java.util.*;
class DinnerPlates {
    // 仿 Python：l 为可 push 栈索引的最小堆，r 为可 pop 最大索引（存负数模拟最小堆）。
    int c;
    List<List<Integer>> stacks = new ArrayList<>();
    PriorityQueue<Integer> l = new PriorityQueue<>();
    PriorityQueue<Integer> r = new PriorityQueue<>(); // 存 -index
    public DinnerPlates(int capacity) { c = capacity; }

    public void push(int val) {
        if (l.isEmpty()) {
            while (!r.isEmpty() && stacks.get(-r.peek()).isEmpty()) r.poll();
            int i = r.isEmpty() ? 0 : -r.peek() + 1;
            List<Integer> s = new ArrayList<>();
            s.add(val);
            stacks.add(s);
            r.add(-i);
            if (stacks.get(i).size() < c) l.add(i);
        } else {
            int i = l.peek();
            if (stacks.get(i).isEmpty()) r.add(-i);
            stacks.get(i).add(val);
            if (stacks.get(i).size() == c) l.poll();
        }
    }

    public int popAtStack(int index) {
        if (index < stacks.size() && !stacks.get(index).isEmpty()) {
            List<Integer> s = stacks.get(index);
            int ret = s.remove(s.size() - 1);
            if (s.size() == c - 1) l.add(index);
            return ret;
        }
        return -1;
    }

    public int pop() {
        while (!r.isEmpty() && stacks.get(-r.peek()).isEmpty()) r.poll();
        return r.isEmpty() ? -1 : popAtStack(-r.peek());
    }
}
