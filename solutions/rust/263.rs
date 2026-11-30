// 263. Ugly Number
impl Solution {
    // 判断一个数是否只有质因数 2、3 或 5。
    pub fn is_ugly(num: i32) -> bool {
        let mut num = num;
        while num > 1 {
            // 如果 num 不能被 2、3 或 5 整除，则不是丑数
            if num % 2 != 0 && num % 3 != 0 && num % 5 != 0 {
                return false;
            }
            // 否则，去除一个最小的质因数（2、3 或 5）
            let mut d = 2;
            if num % 2 != 0 {
                d = if num % 3 == 0 { 3 } else { 5 };
            }
            num /= d;
        }
        num == 1
    }
}
