// 849. Maximize Distance to Closest Person
impl Solution {
    pub fn max_dist_to_closest(seats: Vec<i32>) -> i32 {
        let n = seats.len();
        // d[i] 记录空位到最近的人的距离，-1 表示未记录
        let mut d = vec![-1i32; n];

        let mut l = 0;
        let mut left = false;
        // 正向遍历，记录到左侧最近的人的距离
        for i in 0..n {
            if seats[i] == 0 {
                if left {
                    l += 1;
                    d[i] = l;
                }
            } else {
                l = 0;
                left = true;
            }
        }

        let mut r = 0;
        let mut right = false;
        // 反向遍历，若右侧更近则覆盖
        for i in (0..n).rev() {
            if seats[i] == 0 {
                if right && (d[i] == -1 || d[i] > r) {
                    r += 1;
                    d[i] = r;
                }
            } else {
                r = 0;
                right = true;
            }
        }

        d.iter().max().copied().unwrap()
    }
}
