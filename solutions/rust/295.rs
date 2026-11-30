// 295. Find Median from Data Stream
use std::cmp::Reverse;
use std::collections::BinaryHeap;

pub struct MedianFinder {
    // Median buffer m holds 1 or 2 values; l is a max-heap, r a min-heap.
    m: Vec<i32>,                               // median buffer (left/right part and middle value)
    l: BinaryHeap<i32>,                        // max-heap (Python's self.l stored negated values)
    r: BinaryHeap<Reverse<i32>>,               // min-heap
}

impl MedianFinder {
    pub fn new() -> Self {
        // Initialize the data structure to store the left/right parts and the middle value(s)
        MedianFinder { m: Vec::new(), l: BinaryHeap::new(), r: BinaryHeap::new() }
    }

    pub fn add_num(&mut self, num: i32) {
        // If the median buffer is empty, just add the first number
        if self.m.is_empty() {
            self.m = vec![num];
        } else if self.m.len() == 1 {
            // If the median buffer has one element
            let mid = self.m[0];
            if num >= mid {
                // New number >= current median: push through the right min-heap
                self.r.push(Reverse(num));
                self.m = vec![mid, self.r.peek().unwrap().0];
                self.r.pop();
            } else {
                // New number < current median: adjust the heap and update the median
                self.l.push(num);
                self.m = vec![*self.l.peek().unwrap(), mid];
                self.l.pop();
            }
        } else {
            // If the median buffer has two elements
            let (m1, m2) = (self.m[0], self.m[1]);
            if num >= m2 {
                // New number >= the second median
                self.r.push(Reverse(num));
                self.l.push(m1);
                self.m = vec![m2];
            } else if num <= m1 {
                // New number < the first median
                self.l.push(num);
                self.r.push(Reverse(m2));
                self.m = vec![m1];
            } else {
                // New number lies between the two medians: adjust both heaps and update the median
                self.l.push(m1);
                self.r.push(Reverse(m2));
                self.m = vec![num];
            }
        }
    }

    pub fn find_median(&self) -> f64 {
        // Compute the average of the current median buffer as the median
        let s: i32 = self.m.iter().sum();
        s as f64 / self.m.len() as f64
    }
}
