// 871. Minimum Number of Refueling Stops
use std::cmp::Reverse;
use std::collections::BinaryHeap;
use std::collections::HashSet;

impl Solution {
    // 忠实还原 Python 的堆解法：状态 (refill, -fuel, pos, index)，按 refill 作小顶堆
    pub fn min_refuel_stops(target: i32, start_fuel: i32, stations: Vec<Vec<i32>>) -> i32 {
        let mut heap: BinaryHeap<Reverse<(i64, i64, i64, i64)>> = BinaryHeap::new();
        let mut memo: HashSet<(i64, i64)> = HashSet::new();
        heap.push(Reverse((0, -(start_fuel as i64), 0, 0)));
        let n = stations.len() as i64;

        while let Some(&Reverse(state)) = heap.peek() {
            heap.pop();
            let (refill, neg_fuel, pos, index) = state;
            let fuel = -neg_fuel;
            if index == n && fuel - ((target as i64) - pos) >= 0 {
                return refill as i32;
            } else {
                let s_pos = stations[index as usize][0] as i64;
                let add = stations[index as usize][1] as i64;
                if memo.insert((index, refill)) && fuel - (s_pos - pos) >= 0 {
                    // 加油
                    heap.push(Reverse((
                        refill + 1,
                        -(fuel - (s_pos - pos) + add),
                        s_pos,
                        index + 1,
                    )));
                    // 不加油
                    heap.push(Reverse((refill, -(fuel - (s_pos - pos)), s_pos, index + 1)));
                }
            }
        }
        -1
    }
}
