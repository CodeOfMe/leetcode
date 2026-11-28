// 310. Minimum Height Trees
import java.util.*;
class Solution {
    // Topological leaf-peeling: iteratively strip leaves, the last one or two remaining nodes are the optimal roots
    public List<Integer> findMinHeightTrees(int n, List<List<Integer>> edges) {
        if (n == 1) {
            List<Integer> only = new ArrayList<>();
            only.add(0);
            return only;
        }

        // Build the adjacency table (using a set makes it convenient to remove neighbor nodes)
        List<Set<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new HashSet<>());
        for (List<Integer> e : edges) {
            adj.get(e.get(0)).add(e.get(1));
            adj.get(e.get(1)).add(e.get(0));
        }

        // Find all leaf nodes (degree is 1)
        List<Integer> leaves = new ArrayList<>();
        for (int i = 0; i < n; i++) if (adj.get(i).size() == 1) leaves.add(i);

        while (n > 2) {
            n -= leaves.size();          // Update the node count
            List<Integer> newleaves = new ArrayList<>();
            for (int i : leaves) {
                int j = adj.get(i).iterator().next();  // A leaf has only one neighbor node
                adj.get(i).remove(j);
                adj.get(j).remove(i);
                if (adj.get(j).size() == 1) newleaves.add(j);
            }
            leaves = newleaves;
        }
        return leaves;
    }
}
