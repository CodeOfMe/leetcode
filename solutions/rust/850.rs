// 850. Rectangle Area II
use std::collections::BTreeSet;

impl Solution {
    // 扫描线：按 y 处理矩形上下边界事件，count 维护每个 x 区间的覆盖次数
    pub fn rectangle_area(rectangles: Vec<Vec<i32>>) -> i32 {
        // 收集所有 x 边界点，外加 0，排序去重
        let mut set = BTreeSet::new();
        set.insert(0i64);
        for r in &rectangles {
            set.insert(r[0] as i64);
            set.insert(r[2] as i64);
        }
        let xs: Vec<i64> = set.into_iter().collect();
        let xidx = |v: i64| -> usize {
            xs.binary_search(&v).unwrap()
        };

        let mut count = vec![0i32; xs.len() + 1];

        // 事件 (y, x1, x2, sig)，元组序即字典序，与 Python 排序一致
        let mut l: Vec<(i64, i64, i64, i64)> = Vec::new();
        for r in &rectangles {
            l.push((r[1] as i64, r[0] as i64, r[2] as i64, 1));
            l.push((r[3] as i64, r[0] as i64, r[2] as i64, -1));
        }
        l.sort();

        const MOD: i64 = 1_000_000_007;
        let (mut cur_y, mut cur_x_sum, mut area): (i64, i64, i64) = (0, 0, 0);
        for (y, x1, x2, sig) in l {
            area = (area + (y - cur_y) % MOD * (cur_x_sum % MOD)) % MOD;
            cur_y = y;

            let (i1, i2) = (xidx(x1), xidx(x2));
            for i in i1..i2 {
                count[i] += sig as i32;
            }

            // 重新统计被覆盖的 x 总长度
            cur_x_sum = 0;
            for i in 0..xs.len() - 1 {
                if count[i] != 0 {
                    cur_x_sum += xs[i + 1] - xs[i];
                }
            }
        }
        area as i32
    }
}
