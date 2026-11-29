// 1186. Maximum Subarray Sum with One Deletion
impl Solution {
    // 用前缀/后缀最大子数组和（Kadane 变体），枚举被删除的位置
    pub fn maximum_sum(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut l_sum = vec![0i32; n]; // 以 i 结尾的最大子数组和
        let mut r_sum = vec![0i32; n]; // 以 i 开头的最大子数组和

        // 正向累积：sm - mn 即以 i 结尾的最大子数组和
        let mut sm = 0i32;
        let mut mn = 0i32;
        for i in 0..n {
            sm += arr[i];
            l_sum[i] = sm - mn;
            mn = mn.min(sm);
        }
        // 逆向累积：以 i 开头的最大子数组和
        sm = 0;
        mn = 0;
        for i in (0..n).rev() {
            sm += arr[i];
            r_sum[i] = sm - mn;
            mn = mn.min(sm);
        }

        let mut res = i32::MIN;
        let mut mx = i32::MIN;
        let mut has_non_neg = false;
        for i in 0..n {
            // 非负：不删除，包含 i；负数：删除 i
            let cur = if arr[i] >= 0 {
                l_sum[i] + r_sum[i] - arr[i]
            } else {
                l_sum[i] + r_sum[i] - 2 * arr[i]
            };
            res = res.max(cur);
            if arr[i] >= 0 {
                has_non_neg = true;
            }
            mx = mx.max(arr[i]);
        }
        // 有非负数则返回带删除的最大和，否则只能保留单个最大值
        if has_non_neg {
            res
        } else {
            mx
        }
    }
}
