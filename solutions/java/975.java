// 975. Odd Even Jump
import java.util.*;
class Solution {
    public int oddEvenJumps(int[] A) {
        int n = A.length;
        int[] nextHigher = new int[n], nextLower = new int[n];

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) order[i] = i;

        // next_higher：值升序，相同下标升序
        Arrays.sort(order, (i, j) -> A[i] != A[j] ? Integer.compare(A[i], A[j]) : Integer.compare(i, j));
        Deque<Integer> st = new ArrayDeque<>();
        for (int i : order) {
            while (!st.isEmpty() && st.peek() < i) nextHigher[st.pop()] = i;
            st.push(i);
        }
        st.clear();

        // next_lower：值降序，相同下标升序
        Arrays.sort(order, (i, j) -> A[i] != A[j] ? Integer.compare(A[j], A[i]) : Integer.compare(i, j));
        for (int i : order) {
            while (!st.isEmpty() && st.peek() < i) nextLower[st.pop()] = i;
            st.push(i);
        }

        // 反向 DP
        int[] higher = new int[n], lower = new int[n];
        higher[n - 1] = lower[n - 1] = 1;
        int total = 1;
        for (int i = n - 2; i >= 0; i--) {
            higher[i] = lower[nextHigher[i]];
            lower[i] = higher[nextLower[i]];
            total += higher[i];
        }
        return total;
    }
}
