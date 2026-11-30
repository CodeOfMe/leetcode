// 933. Number of Recent Calls
import java.util.*;

class RecentCounter {
    // 队列保存最近 3000ms 内的时间戳
    Queue<Integer> q;

    public RecentCounter() {
        q = new ArrayDeque<>();
    }

    public int ping(int t) {
        q.add(t);
        while (q.peek() < t - 3000) q.poll();
        return q.size();
    }
}
