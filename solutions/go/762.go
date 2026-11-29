// 762. Prime Number of Set Bits in Binary Representation
package sol

import "math/bits"

// 统计 [L,R] 内二进制 1 的个数为素数的整数个数。
// 忠实还原 Python：每轮同时检查 L 与 R，再 L++、R--（当 L==R 时会重复计数）。
func countPrimeSetBits(left int, right int) int {
    prime := map[int]bool{2: true, 3: true, 5: true, 7: true, 11: true, 13: true, 17: true, 19: true}
    count := 0
    for L, R := left, right; L <= R; L, R = L+1, R-1 {
        if prime[bits.OnesCount(uint(L))] {
            count++
        }
        if prime[bits.OnesCount(uint(R))] {
            count++
        }
    }
    return count
}
