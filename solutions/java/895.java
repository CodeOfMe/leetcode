// 895. Maximum Frequency Stack
import java.util.*;
class FreqStack {
    Map<Integer, Integer> freq = new HashMap<>();           // 每个元素当前频率
    Map<Integer, Deque<Integer>> stacks = new HashMap<>();  // 按频率分组的栈
    int maxFreq = 0;

    public FreqStack() {}

    public void push(int x) {
        int f = freq.getOrDefault(x, 0) + 1;               // freq[x] += 1
        freq.put(x, f);
        maxFreq = Math.max(maxFreq, f);                    // 更新最大频率
        stacks.computeIfAbsent(f, k -> new ArrayDeque<>()).push(x);
    }

    public int pop() {
        Deque<Integer> stk = stacks.get(maxFreq);
        int num = stk.pop();                               // 弹出最大频率栈顶
        freq.put(num, freq.get(num) - 1);
        if (stk.isEmpty()) maxFreq -= 1;                   // 该频率栈空则降频
        return num;
    }
}
