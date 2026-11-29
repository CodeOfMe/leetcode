// 1247. Minimum Swaps to Make Strings Equal
package sol

// 统计错位对 xy 与 yx；同向两两配对各 1 次，剩余异向一对需 2 次
func minimumSwap(s1 string, s2 string) int {
	xy, yx := 0, 0
	for i := 0; i < len(s1); i++ {
		if s1[i] == 'x' && s2[i] == 'y' {
			xy++
		} else if s1[i] == 'y' && s2[i] == 'x' {
			yx++
		}
	}
	if xy%2 != yx%2 {
		return -1
	}
	return (xy+yx)/2 + (xy%2)*2
}
