// 915. Partition Array into Disjoint Intervals
impl Solution {
    pub fn partition_disjoint(a: Vec<i32>) -> i32 {
        // l_max 记录左端到 i 的最大值，r_min 记录 i 到右端的最小值
        let n = a.len();
        let mut l_max = vec![0i32; n];
        let mut r_min = vec![0i32; n];
        let mut mx = i32::MIN;
        let mut mn = i32::MAX;
        for i in 0..n {
            mx = mx.max(a[i]);
            l_max[i] = mx;
        }
        let mut i = n;
        while i > 0 {
            i -= 1;
            mn = mn.min(a[i]);
            r_min[i] = mn;
        }
        for i in 0..n - 1 {
            if l_max[i] <= r_min[i + 1] {
                return (i + 1) as i32;
            }
        }
        n as i32
    }
}
