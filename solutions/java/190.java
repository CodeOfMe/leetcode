// 190. Reverse Bits
class Solution {
    // 把 32 位整数的二进制位整体反转（对应 Python 的 bin(n)[2:].zfill(32)[::-1]）
    // you need treat n as an unsigned value
    public int reverseBits(int n) {
        int res = 0;
        for (int i = 0; i < 32; i++) {
            res = (res << 1) | (n & 1);
            n >>>= 1; // 无符号右移
        }
        return res;
    }
}
