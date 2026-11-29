// 502. IPO
use std::collections::BinaryHeap;
use std::cmp::Reverse;

impl Solution {
    pub fn find_maximized_capital(k: i32, mut w: i32, profits: Vec<i32>, capital: Vec<i32>) -> i32 {
        // 仿 Python：new 为按资本最小堆（用 Reverse 包 (capital, profit)），
        // pool 为按利润最大堆。每次把 capital<=w 的项目移入 pool，再取最大利润累加到 w。
        let mut newh: BinaryHeap<Reverse<(i32, i32)>> = BinaryHeap::new();
        for i in 0..capital.len() {
            newh.push(Reverse((capital[i], profits[i])));
        }
        let mut pool: BinaryHeap<i32> = BinaryHeap::new();
        for _ in 0..k {
            while let Some(&Reverse((c, p))) = newh.peek() {
                if c <= w {
                    newh.pop();
                    pool.push(p);
                } else {
                    break;
                }
            }
            match pool.pop() {
                Some(p) => w += p,
                None => break,
            }
        }
        w
    }
}
