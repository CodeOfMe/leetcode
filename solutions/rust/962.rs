// 962. Maximum Width Ramp
impl Solution {
    pub fn max_width_ramp(a: Vec<i32>) -> i32 {
        let n = a.len();
        // 数值 -> 该值出现的最小/最大下标；按值排序后逐元素扫描
        let mut idx: Vec<usize> = (0..n).collect();
        // 稳定排序，值相等时按下标升序（贴近 Python）
        idx.sort_by_key(|&i| a[i]);
        // 忠实还原 Python：对排序后的每个元素逐个更新 mx 与 ind
        let mut ind: usize = usize::MAX;
        let mut mx: i32 = 0;
        let mut i = 0usize;
        while i < n {
            let mut j = i;
            let mut lo = idx[i];
            let mut hi = idx[i];
            while j + 1 < n && a[idx[j + 1]] == a[idx[i]] {
                j += 1;
                if idx[j] < lo { lo = idx[j]; }
                if idx[j] > hi { hi = idx[j]; }
            }
            let count = j - i + 1;
            for _ in 0..count {
                if ind != usize::MAX {
                    let cand = hi as i32 - ind as i32;
                    if cand > mx { mx = cand; }
                }
                if lo < ind { ind = lo; }
            }
            i = j + 1;
        }
        mx
    }
}
