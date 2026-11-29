// 835. Image Overlap
impl Solution {
    pub fn largest_overlap(a: Vec<Vec<i32>>, b: Vec<Vec<i32>>) -> i32 {
        let n = a.len() as i32;
        let mut best = 0;
        // 枚举所有平移量 (-n+1 .. n-1)
        for v in -n + 1..=n - 1 {
            for h in -n + 1..=n - 1 {
                let mut ov = 0;
                for i in 0..n {
                    for j in 0..n {
                        let r = i + v;
                        let c = j + h;
                        if r >= 0 && r < n && c >= 0 && c < n {
                            ov += a[i as usize][j as usize] & b[r as usize][c as usize];
                        }
                    }
                }
                if ov > best {
                    best = ov;
                }
            }
        }
        best
    }
}
