// 313. Super Ugly Number
import java.util.*;
class Solution {
    // Faithful port of the heap-based solution: a min-heap stores candidate super ugly numbers,
    // a hash set marks numbers already generated to avoid duplicates.
    // Python uses big ints natively, so use long here for the products.
    public int nthSuperUglyNumber(int n, int[] primes) {
        // Initialize with the first super ugly number 1, the min-heap, and the used set
        PriorityQueue<Long> heap = new PriorityQueue<>();
        HashSet<Long> used = new HashSet<>();
        long num = 1L;    // arr = [1]

        // Compute from the second super ugly number up to the n-th
        for (int i = 1; i < n; i++) {
            for (int p : primes) {
                long newNum = (long) p * num;   // Generate new candidates and push them
                if (used.add(newNum)) {
                    heap.offer(newNum);
                }
            }
            num = heap.poll();  // Pop the minimum as the current super ugly number
        }

        return (int) num;       // The last element is the n-th super ugly number
    }
}
