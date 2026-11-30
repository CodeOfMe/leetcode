// 886. Possible Bipartition
import java.util.*;
class Solution {
    int[] group;
    Map<Integer, Set<Integer>> disliked;

    // 尝试把 node 划分到组 p，冲突返回 false（递归 merge）
    private boolean mergeNode(int node, int p) {
        group[node] = p;
        for (int v : disliked.getOrDefault(node, Collections.emptySet())) {
            // v 已同组，或未划分且递归划分失败
            if (group[v] == p || (group[v] == v && !mergeNode(v, -p)))
                return false;
        }
        return true;
    }

    public boolean possibleBipartition(int N, int[][] dislikes) {
        group = new int[N + 1];
        for (int i = 0; i <= N; i++) group[i] = i;
        disliked = new HashMap<>();
        for (int[] d : dislikes) {
            disliked.computeIfAbsent(d[0], k -> new HashSet<>()).add(d[1]);
            disliked.computeIfAbsent(d[1], k -> new HashSet<>()).add(d[0]);
        }
        for (int i = 1; i <= N; i++)
            if (group[i] == i && !mergeNode(i, 2001))
                return false;
        return true;
    }
}
