// 721. Accounts Merge
import java.util.*;
class Solution {
    // 邻接表 + DFS：把同一账户里的邮箱连成边，连通分量即同一人。
    void explore(String mail, Map<String, List<String>> edges,
                 Set<String> visited, List<String> q) {
        q.add(mail);
        visited.add(mail);
        for (String v : edges.getOrDefault(mail, Collections.emptyList())) {
            if (!visited.contains(v)) explore(v, edges, visited, q);
        }
    }

    public List<List<String>> accountsMerge(List<List<String>> accounts) {
        Map<String, List<String>> edges = new HashMap<>();
        Map<String, String> owner = new HashMap<>();
        Set<String> visited = new HashSet<>();
        List<List<String>> res = new ArrayList<>();

        for (List<String> acc : accounts) {
            // 首个元素是名字，其余是邮箱；相邻不同邮箱之间连边
            owner.put(acc.get(1), acc.get(0));
            for (int i = 1; i + 1 < acc.size(); i++) {
                if (!acc.get(i).equals(acc.get(i + 1))) {
                    edges.computeIfAbsent(acc.get(i), k -> new ArrayList<>()).add(acc.get(i + 1));
                    edges.computeIfAbsent(acc.get(i + 1), k -> new ArrayList<>()).add(acc.get(i));
                }
            }
        }

        for (List<String> acc : accounts) {
            if (!visited.contains(acc.get(1))) {
                List<String> q = new ArrayList<>();
                explore(acc.get(1), edges, visited, q);
                Collections.sort(q);
                List<String> row = new ArrayList<>();
                row.add(acc.get(0));
                row.addAll(q);
                res.add(row);
            }
        }
        return res;
    }
}
