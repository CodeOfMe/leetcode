// 371. Sum of Two Integers
impl Solution {
    // 用异或求不进位和、与后左移求进位，循环直到进位为 0。
    // 用 wrapping 运算模拟 32 位补码，避免溢出 panic。
    pub fn get_sum(mut a: i32, mut b: i32) -> i32 {
        while b != 0 {
            let carry = (a & b).wrapping_shl(1); // 进位部分
            a = a ^ b;                           // 不进位部分
            b = carry;
        }
        a
    }
}
