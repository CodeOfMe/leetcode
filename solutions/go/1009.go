// 1009. Complement of Base 10 Integer
package sol

// bitwiseComplement 找覆盖 N 所有位的全 1 掩码 M，返回 N ^ M。
func bitwiseComplement(N int) int {
    if N == 0 {
        return 1
    }
    M, m := 0, 0
    for !(M != 0 && M >= N) {
        M += 1 << uint(m)
        m++
    }
    return N ^ M
}
