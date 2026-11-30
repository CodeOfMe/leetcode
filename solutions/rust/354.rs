// 354. Russian Doll Envelopes
impl Solution {
    // 忠实还原 Python 版：按宽度升序、高度降序排序后，对高度做最长递增子序列（二分 tails）。
    pub fn max_envelopes(envelopes: Vec<Vec<i32>>) -> i32 {
        let mut env = envelopes;
        env.sort_by(|a, b| {
            if a[0] != b[0] {
                a[0].cmp(&b[0]) // 宽度升序
            } else {
                b[1].cmp(&a[1]) // 高度降序
            }
        });
        let mut tails: Vec<i32> = Vec::new();
        for e in &env {
            let h = e[1];
            // bisect_left(tails, h)：第一个 >= h 的位置
            let mut lo = 0usize;
            let mut hi = tails.len();
            while lo < hi {
                let m = (lo + hi) / 2;
                if tails[m] < h {
                    lo = m + 1;
                } else {
                    hi = m;
                }
            }
            if lo == tails.len() {
                tails.push(h); // 更长的递增子序列
            } else {
                tails[lo] = h; // 替换对应位置
            }
        }
        tails.len() as i32
    }
}
