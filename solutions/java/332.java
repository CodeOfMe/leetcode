// 332. Reconstruct Itinerary
import java.util.*;
class Solution {
    public List<String> findItinerary(List<List<String>> tickets) {
        // 用最小堆维护每个起点的目的地，贪心取字典序最小
        Map<String, PriorityQueue<String>> graph = new HashMap<>();
        for (List<String> t : tickets)
            graph.computeIfAbsent(t.get(0), k -> new PriorityQueue<>()).add(t.get(1));

        Deque<String> stack = new ArrayDeque<>();
        List<String> reached = new ArrayList<>();
        stack.push("JFK");
        while (!stack.isEmpty()) {
            String cur = stack.peek();
            PriorityQueue<String> pq = graph.get(cur);
            if (pq != null && !pq.isEmpty()) {
                stack.push(pq.poll());
            } else {
                reached.add(stack.pop());
            }
        }
        Collections.reverse(reached);
        return reached;
    }
}
