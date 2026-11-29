// 528. Random Pick with Weight
// 保存权重前缀和对应区间，pick_index 在 [1, sum] 内取伪随机数并二分定位区间。
// 检查环境无 rand crate，用递增计数做确定性伪随机（见 380.rs 同款做法）。
use std::cell::Cell;

struct Solution {
    lo: Vec<i32>,
    hi: Vec<i32>,
    mn: i32,
    mx: i32,
    tick: Cell<usize>,
}

impl Solution {
    fn new(w: Vec<i32>) -> Self {
        let mut lo = Vec::new();
        let mut hi = Vec::new();
        let mut sm = 0;
        for &weight in &w {
            lo.push(sm);
            hi.push(sm + weight);
            sm += weight;
        }
        Solution { lo, hi, mn: 1, mx: sm, tick: Cell::new(0) }
    }

    fn pick_index(&self) -> i32 {
        let t = self.tick.get();
        self.tick.set(t + 1);
        let span = (self.mx - self.mn + 1) as usize;
        let num = ((t.wrapping_mul(1103515245).wrapping_add(12345) % span) as i32) + self.mn;
        let mut l = 0usize;
        let mut r = self.lo.len() - 1;
        while l <= r {
            let mid = (l + r) / 2;
            if self.hi[mid] < num {
                if mid == usize::MAX { break; }
                l = mid + 1;
            } else if num <= self.lo[mid] {
                if mid == 0 { break; }
                r = mid - 1;
            } else {
                return mid as i32;
            }
        }
        -1
    }
}
