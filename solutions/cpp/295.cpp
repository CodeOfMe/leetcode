// 295. Find Median from Data Stream
#include "common.h"

class MedianFinder {
private:
    // Median buffer m holds 1 or 2 values; l is a max-heap, r a min-heap.
    vector<int> m;            // median buffer (left/right part and the middle value)
    priority_queue<int> l;    // max-heap (Python's self.l stored negated values)
    priority_queue<int, vector<int>, greater<int>> r;  // min-heap

public:
    // Initialize the data structure to store the left/right parts and the middle value(s)
    MedianFinder() {}

    void addNum(int num) {
        // If the median buffer is empty, just add the first number
        if (m.empty()) {
            m = {num};
        } else if (m.size() == 1) {     // If the median buffer has one element
            int mid = m[0];
            if (num >= mid) {
                // New number >= current median: push through the right min-heap
                r.push(num);
                m = {mid, r.top()};
                r.pop();
            } else {
                // New number < current median: adjust the heap and update the median
                l.push(num);
                m = {l.top(), mid};
                l.pop();
            }
        } else {                        // If the median buffer has two elements
            int m1 = m[0], m2 = m[1];
            if (num >= m2) {
                // New number >= the second median
                r.push(num);
                l.push(m1);
                m = {m2};
            } else if (num <= m1) {
                // New number < the first median
                l.push(num);
                r.push(m2);
                m = {m1};
            } else {
                // New number lies between the two medians: adjust both heaps and update the median
                l.push(m1);
                r.push(m2);
                m = {num};
            }
        }
    }

    double findMedian() {
        // Compute the average of the current median buffer as the median
        double s = 0;
        for (int x : m) s += x;
        return s / m.size();
    }
};
