// 862. Shortest Subarray with Sum at Least K
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    // 忠实还原 Python 的堆解法：最小堆按 (前缀和, 下标) 排序
    pub fn shortest_subarray(a: Vec<i32>, k: i32) -> i32 {
        let mut heap: BinaryHeap<Reverse<(i64, i64)>> = BinaryHeap::new();
        let inf: i64 = 1i64 << 60;
        let mut l: i64 = inf;
        let mut sm: i64 = 0;
        heap.push(Reverse((0, -1))); // 初始 (0, -1) 处理边界

        for (i, &num) in a.iter().enumerate() {
            sm += num as i64;        // 累加前缀和
            let dif = sm - k as i64; // 目标差值
            // 堆顶满足条件或长度不再更优时弹出并更新最小长度
            while let Some(&Reverse((ps, pi))) = heap.peek() {
                if ps <= dif || (i as i64) - pi >= l {
                    let Reverse((ps, pi)) = heap.pop().unwrap();
                    if (i as i64) - pi < l {
                        l = (i as i64) - pi;
                    }
                } else {
                    break;
                }
            }
            heap.push(Reverse((sm, i as i64))); // 当前前缀和入堆
        }
        if l == inf {
            -1
        } else {
            l as i32
        }
    }
}
