// 1052. Grumpy Bookstore Owner
impl Solution {
    // 滑动窗口求愤怒时段变平静后的最大增益
    pub fn max_satisfied(customers: Vec<i32>, grumpy: Vec<i32>, x: i32) -> i32 {
        let x = x as usize;
        let n = grumpy.len();
        let mut dif = 0;
        for j in 0..x {
            dif += customers[j] * grumpy[j];
        }
        let mut mx = dif;
        for j in x..n {
            dif += customers[j] * grumpy[j] - customers[j - x] * grumpy[j - x];
            mx = mx.max(dif);
        }
        let base: i32 = (0..n)
            .filter(|&j| grumpy[j] == 0)
            .map(|j| customers[j])
            .sum();
        base + mx
    }
}
