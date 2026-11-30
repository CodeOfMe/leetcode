// 667. Beautiful Arrangement II
impl Solution {
    // 构造 1..n 的排列，使相邻元素之差恰好覆盖 k 个不同值
    pub fn construct_array(n: i32, k: i32) -> Vec<i32> {
        let mut res = vec![0i32; n as usize];
        let (mut left, mut right) = (0i32, n + 1);
        let mut i = 0i32;
        let mut k = k;
        while i < n {
            // k 用完后按奇偶性填充剩余递增/递减序列
            if k == 1 {
                if i % 2 == 0 {
                    while i < n {
                        right -= 1;
                        res[i as usize] = right;
                        i += 1;
                    }
                } else {
                    while i < n {
                        left += 1;
                        res[i as usize] = left;
                        i += 1;
                    }
                }
                return res;
            }
            // 否则按奇偶交替取两端，同时减少 k
            if i % 2 != 0 {
                right -= 1;
                res[i as usize] = right;
            } else {
                left += 1;
                res[i as usize] = left;
            }
            k -= 1;
            i += 1;
        }
        res
    }
}
