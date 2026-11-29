// 815. Bus Routes
import java.util.*;
class Solution {
    // BFS 按“乘车次数”分层：travel 是当前层可达的站点集合，
    // 每扩展一层 travelTaken 加一；path 是站点 -> 线路索引 的邻接表。
    public int numBusesToDestination(int[][] routes, int source, int target) {
        if (source == target) return 0;
        Map<Integer, List<Integer>> path = new HashMap<>();
        for (int i = 0; i < routes.length; i++)
            for (int bus : routes[i])
                path.computeIfAbsent(bus, k -> new ArrayList<>()).add(i);

        Set<Integer> used = new HashSet<>();
        List<Integer> travel = new ArrayList<>();
        travel.add(source);
        int travelTaken = 0;
        while (!travel.isEmpty()) {
            List<Integer> newTravel = new ArrayList<>();
            for (int bus : travel) {
                if (bus == target) return travelTaken;
                for (int route : path.getOrDefault(bus, Collections.emptyList())) {
                    if (used.contains(route)) continue;
                    used.add(route);
                    for (int nextBus : routes[route])
                        if (nextBus != bus) newTravel.add(nextBus);
                }
            }
            travelTaken += 1;
            travel = newTravel;
        }
        return -1;
    }
}
