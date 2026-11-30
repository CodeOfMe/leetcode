// 670. Maximum Swap
impl Solution {
    // 枚举所有 i<j 的交换机会，取能得到的最大数字
    pub fn maximum_swap(num: i32) -> i32 {
        let bytes: Vec<u8> = num.to_string().into_bytes();
        let len = bytes.len();
        let mut res = num;
        let mut i = 0usize;
        while i + 1 < len {
            let mut j = i + 1;
            while j < len {
                if bytes[j] > bytes[i] {
                    // 交换位置 i 与 j 上的数字后组成新数
                    let mut t = bytes.clone();
                    t.swap(i, j);
                    let s: String = t.into_iter().map(|b| b as char).collect();
                    if let Ok(v) = s.parse::<i32>() {
                        if v > res {
                            res = v;
                        }
                    }
                }
                j += 1;
            }
            i += 1;
        }
        res
    }
}
