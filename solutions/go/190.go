// 190. Reverse Bits
package sol

// 把 32 位无符号整数的二进制位整体反转（对应 Python 的 bin(n)[2:].zfill(32)[::-1]）
func reverseBits(num uint32) uint32 {
    var res uint32 = 0
    for i := 0; i < 32; i++ {
        res = (res << 1) | (num & 1)
        num >>= 1
    }
    return res
}
