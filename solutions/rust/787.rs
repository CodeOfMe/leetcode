// 787. Cheapest Flights Within K Stops
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    // Dijkstra 风格优先队列搜索，返回不超过 K 次中转的最便宜票价，否则 -1
    pub fn find_cheapest_price(n: i32, flights: Vec<Vec<i32>>, src: i32, dst: i32, k: i32) -> i32 {
        let n = n as usize;
        let mut flight: Vec<Vec<(usize, i32)>> = vec![Vec::new(); n]; // 出发地 -> [(目的地, 价格)]
        for f in &flights {
            flight[f[0] as usize].push((f[1] as usize, f[2]));
        }

        // 优先队列存 (价格, 城市, 剩余中转次数)，用 Reverse 实现最小堆
        let mut heap: BinaryHeap<Reverse<(i32, usize, i32)>> = BinaryHeap::new();
        heap.push(Reverse((0, src as usize, k + 1))); // 起点价格 0，K+1 次中转机会

        while let Some(Reverse((price, city, stop))) = heap.pop() {
            if city == dst as usize {
                return price; // 到达目的地即返回
            } else if stop > 0 {
                for &(c, p) in &flight[city] {
                    heap.push(Reverse((price + p, c, stop - 1)));
                }
            }
        }
        -1
    }
}
