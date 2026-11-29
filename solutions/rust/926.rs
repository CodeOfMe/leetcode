// 926. Flip String to Monotone Increasing
impl Solution {
    // res/cur 初始为 s 中 '0' 的个数（全翻成 1 的成本），逐字符更新最小翻转数
    pub fn min_flips_mono_incr(s: String) -> i32 {
        let mut res = s.chars().filter(|&c| c == '0').count() as i32;
        let mut cur = res;
        for c in s.chars() {
            let (nres, ncur);
            if c == '1' {
                nres = res; // (res, cur+1)
                ncur = cur + 1;
            } else {
                nres = res.min(cur - 1); // (min(res,cur-1), cur-1)
                ncur = cur - 1;
            }
            res = nres;
            cur = ncur;
        }
        res
    }
}
