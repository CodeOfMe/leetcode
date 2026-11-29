// 600. Non-negative Integers without Consecutive Ones
impl Solution {
    pub fn find_integers(num: i32) -> i32 {
        // 将十进制转换为二进制字符串（等价于 bin(num)[2:]）
        let binstr = format!("{:b}", num);
        let b = binstr.as_bytes();
        let len = b.len();
        let mut sub = 0;
        // 初始化两个数组用于存放以 '0' 和 '1' 开头的合法序列数量
        let mut zero = vec![1i64; len];
        let mut one = vec![1i64; len];

        for i in 1..len {
            // 根据前一个状态更新当前位置的状态数
            let z = zero[i - 1] + one[i - 1];
            let o = zero[i - 1];
            zero[i] = z;
            one[i] = o;
        }

        for i in 1..len {
            // 如果找到连续两个 '1'，停止循环
            if b[i] == b'1' && b[i - 1] == b'1' {
                break;
            }
            // 计算不包含连续 1 的子序列个数
            if b[i] == b'0' && b[i - 1] == b'0' {
                sub += one[len - 1 - i] as i32; // Python 中的 one[-1-i]
            }
        }

        (zero[len - 1] + one[len - 1] - sub as i64) as i32
    }
}
