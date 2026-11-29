// 1248. Count Number of Nice Subarrays
impl Solution {
    // 奇数下标列表加哨兵 -1 与 n；对每个恰含 k 个奇数的窗口累加左右可选数之积
    pub fn number_of_subarrays(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut odds: Vec<i32> = vec![-1];
        for (i, &num) in nums.iter().enumerate() {
            if num % 2 == 1 {
                odds.push(i as i32);
            }
        }
        odds.push(n as i32);
        let mut ans = 0;
        let mut j = k as usize;
        while j + 1 < odds.len() {
            ans += (odds[j - k as usize + 1] - odds[j - k as usize]) * (odds[j + 1] - odds[j]);
            j += 1;
        }
        ans
    }
}
