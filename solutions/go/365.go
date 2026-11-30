// 365. 水壶问题
package sol

// 从 min(a,b) 往下暴力找最大公约数
func gcd(a, b int) int {
    lo := a
    if b < lo {
        lo = b
    }
	for i := lo; i >= 1; i-- {
		if a%i == 0 && b%i == 0 {
			return i
		}
	}
	return 0
}

func canMeasureWater(x int, y int, z int) bool {
	div := 0
	if x*y != 0 { // x,y 有零时 div 记为 0
		div = gcd(x, y)
	}
	if div != 0 {
		return z%div == 0 && z <= x+y
	}
	return z == 0
}
