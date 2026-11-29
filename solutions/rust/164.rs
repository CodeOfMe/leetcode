// 164. 最大间距 (桶排序, 用 i64 防溢出)
impl Solution {
    pub fn maximum_gap(nums: Vec<i32>) -> i32 {
        if nums.len() < 2 {
            return 0;
        }
        let n = nums.len() as i64;
        let mn = *nums.iter().min().unwrap() as i64;
        let mx = *nums.iter().max().unwrap() as i64;
        let b_size = ((mx - mn) / n + 1).max(1);
        let b_num = ((mx - mn) / b_size + 1) as usize;

        let mut bmin = vec![i64::MAX; b_num];
        let mut bmax = vec![i64::MIN; b_num];
        for &x in &nums {
            let x = x as i64;
            let ind = ((x - mn) / b_size) as usize;
            if x < bmin[ind] {
                bmin[ind] = x;
            }
            if x > bmax[ind] {
                bmax[ind] = x;
            }
        }

        let mut gap: i64 = 0;
        // 第 0 个桶一定非空 (包含最小值), 空桶与前桶合并 (prev_max 不变)
        let mut prev_max = bmax[0];
        for i in 1..b_num {
            if bmin[i] == i64::MAX {
                continue;
            }
            if bmin[i] - prev_max > gap {
                gap = bmin[i] - prev_max;
            }
            prev_max = bmax[i];
        }
        gap as i32
    }
}
