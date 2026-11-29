// 799. Champagne Tower
package sol

func champagneTower(poured int, queryRow int, queryGlass int) float64 {
	// 模拟香槟塔：每杯最多盛满 1，溢出的部分平均分给下方左右两杯。
	glasses := make([][]float64, queryRow+1)
	for j := 0; j <= queryRow; j++ {
		glasses[j] = make([]float64, j+1)
	}
	glasses[0][0] = float64(poured)
	for i := 1; i < len(glasses); i++ {
		for j := 0; j < len(glasses[i]); j++ {
			// 左上方杯子溢出
			if j-1 >= 0 && glasses[i-1][j-1] > 1 {
				glasses[i][j] += (glasses[i-1][j-1] - 1) / 2
			}
			// 正上方杯子溢出
			if j <= i-1 && glasses[i-1][j] > 1 {
				glasses[i][j] += (glasses[i-1][j] - 1) / 2
			}
		}
	}
	v := glasses[queryRow][queryGlass]
	if v <= 1 {
		return v
	}
	return 1
}
