// 1131. Maximum Absolute Sum of Any Expression
impl Solution {
    pub fn max_abs_val_expr(arr1: Vec<i32>, arr2: Vec<i32>) -> i32 {
        let mut l1 = Vec::new();
        let mut l2 = Vec::new();
        let mut l3 = Vec::new();
        let mut l4 = Vec::new(); // 四种线性组合
        for i in 0..arr1.len() {
            let i = i as i32;
            l1.push(arr1[i as usize] + arr2[i as usize] + i);
            l2.push(arr1[i as usize] - arr2[i as usize] + i);
            l3.push(-arr1[i as usize] + arr2[i as usize] + i);
            l4.push(-arr1[i as usize] - arr2[i as usize] + i);
        }
        let span = |l: &Vec<i32>| -> i32 { l.iter().max().unwrap() - l.iter().min().unwrap() };
        // 每个组合的 max - min，再取最大
        span(&l1).max(span(&l2)).max(span(&l3)).max(span(&l4))
    }
}
