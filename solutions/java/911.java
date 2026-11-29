// 911. Online Election
import java.util.*;

class TopVotedCandidate {
    // 预先算出每个投票时刻的胜者，查询时用二分定位时刻
    private int[] winners;
    private int[] times;

    public TopVotedCandidate(int[] persons, int[] times) {
        this.times = times;
        this.winners = new int[times.length];
        Map<Integer, Integer> votes = new HashMap<>();
        int winner = 0;
        for (int i = 0; i < persons.length; i++) {
            int p = persons[i];
            int c = votes.getOrDefault(p, 0) + 1;
            votes.put(p, c);
            if (c >= votes.getOrDefault(winner, 0)) winner = p;
            winners[i] = winner;
        }
    }

    public int q(int t) {
        // 等价于 bisect.bisect(times, t) - 1
        int idx = Arrays.binarySearch(times, t);
        if (idx < 0) idx = -idx - 2;
        return winners[idx];
    }
}
