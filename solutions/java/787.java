// 787. Cheapest Flights Within K Stops
import java.util.*;
class Solution {
    // Dijkstra 风格优先队列搜索，返回不超过 K 次中转的最便宜票价，否则 -1
    public int findCheapestPrice(int n, int[][] flights, int src, int dst, int K) {
        Map<Integer, List<int[]>> flight = new HashMap<>();   // 出发地 -> [[目的地, 价格]]
        for (int[] f : flights)
            flight.computeIfAbsent(f[0], x -> new ArrayList<>()).add(new int[]{f[1], f[2]});

        // 优先队列存 [价格, 城市, 剩余中转次数]，按价格排序
        PriorityQueue<int[]> heap = new PriorityQueue<>(Comparator.comparingInt(a -> a[0]));
        heap.offer(new int[]{0, src, K + 1});                 // 起点价格 0，K+1 次中转机会

        while (!heap.isEmpty()) {
            int[] cur = heap.poll();
            int price = cur[0], city = cur[1], stop = cur[2];
            if (city == dst) return price;                    // 到达目的地即返回
            else if (stop > 0) {
                for (int[] cp : flight.getOrDefault(city, Collections.emptyList()))
                    heap.offer(new int[]{price + cp[1], cp[0], stop - 1});
            }
        }
        return -1;
    }
}
