// 1018. Binary Prefix Divisible By 5
impl Solution {
    // 逐个前缀判断能否被 5 整除。每步只对 5 取模避免溢出。
    pub fn prefixes_div_by5(a: Vec<i32>) -> Vec<bool> {
        let mut res = Vec::with_capacity(a.len());
        let mut num = 0i32;
        for &x in &a {
            num = ((num << 1) + x) % 5;
            res.push(num % 5 == 0);
        }
        res
    }
}
