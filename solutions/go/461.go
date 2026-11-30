// 461. Hamming Distance
package sol

// 把两者当 32 位二进制串，统计对应位不同的位数
func hammingDistance(x int, y int) int {
	d := 0
	for i := 0; i < 32; i++ {
		if ((x >> i) & 1) != ((y >> i) & 1) {
			d++
		}
	}
	return d
}
