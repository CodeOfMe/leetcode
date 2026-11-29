// 551. Student Attendance Record I
package sol

// 包含 "LLL" 或 'A' 出现超过一次即不合格
func checkRecord(s string) bool {
	aCount, lRun := 0, 0
	for i := 0; i < len(s); i++ {
		switch s[i] {
		case 'A':
			aCount++
			if aCount > 1 {
				return false
			}
			lRun = 0
		case 'L':
			lRun++
			if lRun >= 3 { // 等价于出现 "LLL"
				return false
			}
		default:
			lRun = 0
		}
	}
	return true
}
