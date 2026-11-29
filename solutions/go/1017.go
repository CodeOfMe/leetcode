// 1017. Convert to Base -2
package sol

// baseNeg2 负二进制转换：反复对 -2 做带余除法（Python divmod 语义），
// 余数为负时调整 n+=1, rem+=2。
func baseNeg2(n int) string {
    var bits []byte
    for n != 0 {
        q := n / -2
        rem := n - q*-2
        if rem < 0 {
            q++
            rem += 2
        }
        bits = append(bits, byte('0'+rem))
        n = q
    }
    if len(bits) == 0 {
        return "0"
    }
    // 反转
    for i, j := 0, len(bits)-1; i < j; i, j = i+1, j-1 {
        bits[i], bits[j] = bits[j], bits[i]
    }
    return string(bits)
}
