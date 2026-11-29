// 1105. Filling Bookcase Shelves
impl Solution {
    pub fn min_height_shelves(books: Vec<Vec<i32>>, shelf_width: i32) -> i32 {
        let n = books.len();
        const INF: i32 = i32::MAX / 2;
        let mut dp = vec![INF; n + 1];
        dp[0] = 0;
        for i in 1..=n {
            let mut max_width = shelf_width;
            let mut max_height = 0;
            let mut j = i as i32 - 1;
            // 枚举当前行从第 j 本书开始往后的放置方案
            while j >= 0 && max_width - books[j as usize][0] >= 0 {
                max_width -= books[j as usize][0];
                max_height = max_height.max(books[j as usize][1]);
                dp[i] = dp[i].min(dp[j as usize] + max_height);
                j -= 1;
            }
        }
        dp[n]
    }
}
