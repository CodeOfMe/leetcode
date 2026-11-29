// 918. Maximum Sum Circular Subarray
impl Solution {
    pub fn max_subarray_sum_circular(a: Vec<i32>) -> i32 {
        let n = a.len();
        let mut r_mx = vec![i64::MIN; n + 1];
        let (mut l_mn, mut res) = (i64::MAX, i64::MIN);
        let (mut l_sm, mut r_sm, mut pre_sm) = (0i64, 0i64, 0i64);

        // 从右向左前缀和，r_mx[i] 为从 i 起的最大后缀和
        for i in (0..n).rev() {
            r_sm += a[i] as i64;
            r_mx[i] = if r_mx[i + 1] > r_sm { r_mx[i + 1] } else { r_sm };
        }
        for i in 0..n {
            pre_sm += a[i] as i64;
            if l_sm < l_mn {
                l_mn = l_sm; // 最小子数组和，处理环形边界
            }
            let mut t = res;
            if pre_sm > t { t = pre_sm; }
            if pre_sm - l_mn > t { t = pre_sm - l_mn; }
            if pre_sm + r_mx[i + 1] > t { t = pre_sm + r_mx[i + 1]; }
            res = t;
            l_sm += a[i] as i64;
        }
        res as i32
    }
}
