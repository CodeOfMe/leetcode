// 712. Minimum ASCII Delete Sum for Two Strings
package sol

func minimumDeleteSum(s1 string, s2 string) int {
	l1, l2 := len(s1)+1, len(s2)+1
	d := make([][]int, l1)
	for i := range d {
		d[i] = make([]int, l2)
	}
	for i := 1; i < l1; i++ {
		for j := 1; j < l2; j++ {
			c1 := int(s1[i-1])
			c2 := int(s2[j-1])
			if s1[i-1] == s2[j-1] {
				d[i][j] = d[i-1][j-1]
			} else {
				a := d[i-1][j] + c1
				b := d[i][j-1] + c2
				c := d[i-1][j-1] + c1 + c2
				m := a
				if b < m {
					m = b
				}
				if c < m {
					m = c
				}
				d[i][j] = m
			}
		}
	}
	return d[l1-1][l2-1]
}
