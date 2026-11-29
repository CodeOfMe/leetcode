// 922. Sort Array By Parity II
impl Solution {
    pub fn sort_array_by_parity_ii(a: Vec<i32>) -> Vec<i32> {
        // 分离出偶数和奇数列表
        let mut even: Vec<i32> = Vec::new();
        let mut odd: Vec<i32> = Vec::new();
        for &x in &a {
            if x % 2 == 0 { even.push(x); } else { odd.push(x); }
        }
        let mut res = vec![0i32; a.len()];
        // 索引偶取偶数、索引奇取奇数，均从末尾弹出（对齐 Python pop()）
        for i in 0..a.len() {
            if i % 2 == 0 {
                res[i] = even.pop().unwrap();
            } else {
                res[i] = odd.pop().unwrap();
            }
        }
        res
    }
}
