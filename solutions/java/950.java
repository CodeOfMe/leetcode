// 950. Reveal Cards In Increasing Order
import java.util.*;
class Solution {
    public int[] deckRevealedIncreasing(int[] deck) {
        Arrays.sort(deck);                   // 升序的牌
        int n = deck.length;
        Deque<Integer> q = new ArrayDeque<>(); // 指示器队列
        for (int i = 0; i < n; i++) q.addLast(i);
        int[] ans = new int[n];
        for (int i = 0; i < n; i++) {
            ans[q.pollFirst()] = deck[i];    // 最小的牌放到队首位置
            if (!q.isEmpty()) { q.addLast(q.pollFirst()); } // 队首移到队尾
        }
        return ans;
    }
}
