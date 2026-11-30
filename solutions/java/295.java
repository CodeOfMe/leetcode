// 295. Find Median from Data Stream
import java.util.*;

class MedianFinder {
    // Median buffer m holds 1 or 2 values; l is a max-heap, r a min-heap.
    private List<Integer> m = new ArrayList<>();          // median buffer (left/right part and middle value)
    private PriorityQueue<Integer> l = new PriorityQueue<>(Collections.reverseOrder()); // max-heap
    private PriorityQueue<Integer> r = new PriorityQueue<>();                            // min-heap

    // Initialize the data structure to store the left/right parts and the middle value(s)
    public MedianFinder() {}

    public void addNum(int num) {
        // If the median buffer is empty, just add the first number
        if (m.isEmpty()) {
            m = new ArrayList<>();
            m.add(num);
        } else if (m.size() == 1) {   // If the median buffer has one element
            int mid = m.get(0);
            if (num >= mid) {
                // New number >= current median: push through the right min-heap
                r.offer(num);
                m = new ArrayList<>();
                m.add(mid); m.add(r.peek());
                r.poll();
            } else {
                // New number < current median: adjust the heap and update the median
                l.offer(num);
                m = new ArrayList<>();
                m.add(l.peek()); m.add(mid);
                l.poll();
            }
        } else {                       // If the median buffer has two elements
            int m1 = m.get(0), m2 = m.get(1);
            if (num >= m2) {
                // New number >= the second median
                r.offer(num);
                l.offer(m1);
                m = new ArrayList<>(); m.add(m2);
            } else if (num <= m1) {
                // New number < the first median
                l.offer(num);
                r.offer(m2);
                m = new ArrayList<>(); m.add(m1);
            } else {
                // New number lies between the two medians: adjust both heaps and update the median
                l.offer(m1);
                r.offer(m2);
                m = new ArrayList<>(); m.add(num);
            }
        }
    }

    public double findMedian() {
        // Compute the average of the current median buffer as the median
        double s = 0;
        for (int x : m) s += x;
        return s / m.size();
    }
}
