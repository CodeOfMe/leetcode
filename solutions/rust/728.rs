// 728. Self Dividing Numbers
// 自除数：可以被它包含的每一位数整除的数。返回 [left, right] 内的所有自除数。
impl Solution {
    pub fn self_dividing_numbers(left: i32, right: i32) -> Vec<i32> {
        let mut res = Vec::new();
        for num in left..=right {
            let mut ok = true;
            let mut x = num;
            while x > 0 {
                let d = x % 10;
                // 某一位为 0 或不能整除则不是自除数
                if d == 0 || num % d != 0 {
                    ok = false;
                    break;
                }
                x /= 10;
            }
            if ok {
                res.push(num);
            }
        }
        res
    }
}
