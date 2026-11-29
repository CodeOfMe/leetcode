// 1093. Statistics from a Large Sample
impl Solution {
    // bisect_right：返回第一个使 acc[idx] > x 的下标（等价 Python 的 bisect.bisect）
    fn bisect_right(acc: &[i64], x: i64) -> usize {
        let mut lo = 0usize;
        let mut hi = acc.len();
        while lo < hi {
            let mid = (lo + hi) / 2;
            if acc[mid] <= x {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    // 计算统计量：最小值、最大值、均值、中位数和众数。返回 5 个 f64。
    pub fn sample_stats(count: Vec<i32>) -> Vec<f64> {
        let n = count.len();
        // 累积计数 acc，用于计算均值、中位数
        let mut acc: Vec<i64> = Vec::with_capacity(n);
        let mut run: i64 = 0;
        for i in 0..n {
            run += count[i] as i64;
            acc.push(run);
        }
        let total = acc[n - 1];

        // 构造有效数据 arr = [(i, count[i])]，并计算均值与众数
        let mut mean_num: f64 = 0.0; // sum(i * c)
        let mut min_val: i64 = -1;
        let mut max_val: i64 = -1;
        let mut mode_cnt: i64 = -1;
        let mut mode_val: i64 = 0;
        for i in 0..n {
            if count[i] == 0 {
                continue;
            }
            if min_val == -1 {
                min_val = i as i64;
            }
            max_val = i as i64;
            mean_num += (i as f64) * (count[i] as f64);
            // 众数取出现次数最多的数值（Python max 取首个最大，等价于严格大于才更新）
            if (count[i] as i64) > mode_cnt {
                mode_cnt = count[i] as i64;
                mode_val = i as i64;
            }
        }

        let mean = mean_num / (total as f64);

        // 中位数：在累积计数数组中找两个中间位置的索引（bisect_right）
        let m1 = Self::bisect_right(&acc, (total - 1) / 2);
        let m2 = Self::bisect_right(&acc, total / 2);

        vec![
            min_val as f64,
            max_val as f64,
            mean,
            (m1 as f64 + m2 as f64) / 2.0,
            mode_val as f64,
        ]
    }
}
