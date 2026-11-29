// 1203. Sort Items by Groups Respecting Dependencies
import java.util.*;
class Solution {
    // Kahn 拓扑排序；返回排序结果，若成环返回空
    private List<Integer> topoSort(List<Integer> points, Map<Integer, Set<Integer>> pre,
                                   Map<Integer, List<Integer>> suc) {
        List<Integer> order = new ArrayList<>();
        Deque<Integer> sources = new ArrayDeque<>();
        for (int p : points) if (pre.getOrDefault(p, Collections.emptySet()).isEmpty()) sources.push(p);
        while (!sources.isEmpty()) {
            int s = sources.pop();
            order.add(s);
            for (int u : suc.getOrDefault(s, Collections.emptyList())) {
                Set<Integer> pu = pre.get(u);
                pu.remove(s);
                if (pu.isEmpty()) sources.push(u);
            }
        }
        if (order.size() != points.size()) return new ArrayList<>();
        return order;
    }

    public List<Integer> sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // 给未分组物品分配新组号
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        Map<Integer, List<Integer>> group2item = new HashMap<>();
        for (int i = 0; i < n; i++)
            group2item.computeIfAbsent(group[i], k -> new ArrayList<>()).add(i);

        // 组间图 g_pre/g_suc，组内物品图 t_pre/t_suc
        Map<Integer, Set<Integer>> gPre = new HashMap<>(), tPre = new HashMap<>();
        Map<Integer, List<Integer>> gSuc = new HashMap<>(), tSuc = new HashMap<>();
        for (int i = 0; i < n; i++) {
            gPre.computeIfAbsent(group[i], k -> new HashSet<>());
            tPre.computeIfAbsent(i, k -> new HashSet<>());
        }
        for (int i = 0; i < n; i++) {
            for (int j : beforeItems.get(i)) {
                if (group[i] == group[j]) {
                    tPre.get(i).add(j);
                    gSucEmpty(tSuc, j, i);
                } else {
                    gPre.get(group[i]).add(group[j]);
                    gSucEmpty(gSuc, group[j], group[i]);
                }
            }
        }

        // 先对组拓扑排序
        List<Integer> allGroups = new ArrayList<>(group2item.keySet());
        List<Integer> groupsOrder = topoSort(allGroups, gPre, gSuc);
        if (groupsOrder.size() != allGroups.size()) return new ArrayList<>();

        // 再对每个组内物品拓扑排序
        List<Integer> tOrder = new ArrayList<>();
        for (int g : groupsOrder) {
            List<Integer> items = group2item.get(g);
            List<Integer> iOrder = topoSort(items, tPre, tSuc);
            if (iOrder.size() != items.size()) return new ArrayList<>();
            tOrder.addAll(iOrder);
        }
        return tOrder.size() == n ? tOrder : new ArrayList<>();
    }

    private void gSucEmpty(Map<Integer, List<Integer>> suc, int from, int to) {
        suc.computeIfAbsent(from, k -> new ArrayList<>()).add(to);
    }
}
