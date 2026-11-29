// 497. Random Point in Non-overlapping Rectangles
// ranges 为各矩形面积前缀和；pick 时随机取 t∈[1,total]，二分定位矩形后再在矩形内取点。
struct Solution {
    ranges: Vec<i64>,
    rects: Vec<Vec<i32>>,
    seed: i64,
}

impl Solution {
    fn new(rects: Vec<Vec<i32>>) -> Self {
        let mut ranges: Vec<i64> = Vec::new();
        let mut sm: i64 = 0;
        for r in rects.iter() {
            let w = r[2] as i64 - r[0] as i64 + 1;
            let h = r[3] as i64 - r[1] as i64 + 1;
            sm += w * h;
            ranges.push(sm);
        }
        Solution { ranges, rects, seed: 0x2545F4914F6CDD1D }
    }

    // 线性同余伪随机，返回 [0, m)；归档无外部 crate，够用即可。
    fn next_in(&mut self, m: i64) -> i64 {
        self.seed = self.seed
            .wrapping_mul(6364136223846793005)
            .wrapping_add(1442695040888963407);
        (self.seed >> 1).rem_euclid(m)
    }

    fn pick(&mut self) -> Vec<i32> {
        let total = *self.ranges.last().unwrap();
        let t = self.next_in(total) + 1; // [1, total]
        let mut lo = 0usize;
        let mut hi = self.ranges.len() - 1;
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if self.ranges[mid] >= t {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        let r = &self.rects[lo];
        let (x1, y1, x2, y2) = (r[0], r[1], r[2], r[3]);
        let x = x1 + self.next_in((x2 - x1 + 1) as i64) as i32;
        let y = y1 + self.next_in((y2 - y1 + 1) as i64) as i32;
        vec![x, y]
    }
}
