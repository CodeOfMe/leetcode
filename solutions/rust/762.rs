// 762. Prime Number of Set Bits in Binary Representation
impl Solution {
    pub fn count_prime_set_bits(left: i32, right: i32) -> i32 {
        // 统计 [L,R] 内二进制 1 的个数为素数的整数个数。
        // 忠实还原 Python：每轮同时检查 L 与 R，再 L++、R--（当 L==R 时会重复计数）。
        let prime: [bool; 21] =
            [false, false, true, true, false, true, false, true, false, false,
             false, true, false, true, false, false, false, true, false, true, false];
        let mut count = 0i32;
        let mut l = left;
        let mut r = right;
        while l <= r {
            if prime[(l.count_ones() as usize).min(20)] { count += 1; }
            if prime[(r.count_ones() as usize).min(20)] { count += 1; }
            l += 1;
            r -= 1;
        }
        count
    }
}
