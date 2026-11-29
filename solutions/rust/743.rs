// 743. Network Delay Time
use std::collections::{BinaryHeap, HashMap};
use std::cmp::Reverse;

impl Solution {
    pub fn network_delay_time(times: Vec<Vec<i32>>, n: i32, k: i32) -> i32 {
        // 邻接表 + 优先队列（小顶堆）实现 Dijkstra，还原 Python 的 heapq 解法
        let n = n as usize;
        let k = k as usize;
        let mut adj: HashMap<usize, Vec<(usize, i32)>> = HashMap::new();
        for e in &times {
            adj.entry(e[0] as usize).or_default().push((e[1] as usize, e[2]));
        }

        // BinaryHeap 默认大顶堆，用 Reverse 模拟小顶堆
        let mut heap = BinaryHeap::new();
        heap.push(Reverse((0i32, k)));
        let mut t: HashMap<usize, i32> = HashMap::new(); // 已确定最短时间的节点

        while let Some(Reverse((time, node))) = heap.pop() {
            if t.contains_key(&node) {
                continue;
            }
            t.insert(node, time); // 记录当前节点最短时间
            if let Some(nei) = adj.get(&node) {
                for &(v, w) in nei {
                    heap.push(Reverse((time + w, v))); // 更新邻接节点入队
                }
            }
        }

        // 所有节点都可达时返回最长时间，否则 -1
        if t.len() != n {
            return -1;
        }
        t.values().copied().max().unwrap()
    }
}
