// 786. Kth Smallest Prime Fraction
use std::cmp::{Ordering, Reverse};
use std::collections::{BinaryHeap, HashSet};

// 堆元素：分子/分母及其下标 (l, r)。用交叉相乘比较分数值，避免浮点。
#[derive(Eq, PartialEq)]
struct Frac {
    num: i32,
    den: i32,
    l: usize,
    r: usize,
}

impl Ord for Frac {
    fn cmp(&self, other: &Self) -> Ordering {
        // 比较 num/den 与 other.num/other.den：交叉相乘
        let lhs = (self.num as i64) * (other.den as i64);
        let rhs = (other.num as i64) * (self.den as i64);
        lhs.cmp(&rhs)
    }
}

impl PartialOrd for Frac {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

impl Solution {
    // 用最小堆枚举分数，返回第 K 小的质分数 [分子, 分母]
    pub fn kth_smallest_prime_fraction(a: Vec<i32>, k: i32) -> Vec<i32> {
        let n = a.len();
        // 用 Reverse 实现最小堆
        let mut heap: BinaryHeap<Reverse<Frac>> = BinaryHeap::new();
        let mut used: HashSet<(usize, usize)> = HashSet::new();

        heap.push(Reverse(Frac { num: a[0], den: a[n - 1], l: 0, r: n - 1 }));
        used.insert((0usize, n - 1));

        let mut l = 0usize;
        let mut r = n - 1;
        for _ in 0..k {
            let Reverse(f) = match heap.pop() {
                Some(x) => x,
                None => break, // 堆空则结束
            };
            l = f.l;
            r = f.r;

            // 左侧下一个分数组合 (l+1, r)
            if l + 1 < r && !used.contains(&(l + 1, r)) {
                heap.push(Reverse(Frac { num: a[l + 1], den: a[r], l: l + 1, r }));
                used.insert((l + 1, r));
            }
            // 右侧上一个分数组合 (l, r-1)
            if l < r - 1 && !used.contains(&(l, r - 1)) {
                heap.push(Reverse(Frac { num: a[l], den: a[r - 1], l, r: r - 1 }));
                used.insert((l, r - 1));
            }
        }
        vec![a[l], a[r]]
    }
}
