// 923. 3Sum With Multiplicity
package sol

const MOD_923 int64 = 1000000007

// 统计每个元素出现次数，枚举两个值的组合计算满足目标和的三元组数量
func threeSumMulti(A []int, target int) int {
	cnt := map[int]int64{}
	keys := []int{} // 保持首次出现顺序，等价 Counter 的 keys
	for _, x := range A {
		if cnt[x] == 0 {
			keys = append(keys, x)
		}
		cnt[x]++
	}
	var res int64
	// combinations_with_replacement(c, 2)：枚举两个值（可相同）
	for a := 0; a < len(keys); a++ {
		for b := a; b < len(keys); b++ {
			i, j := keys[a], keys[b]
			k := target - i - j
			if i == j && j == k {
				c := cnt[i]
				res += c * (c - 1) * (c - 2) / 6 // C(n,3)
			} else if i == j && j != k {
				c := cnt[i]
				res += c * (c - 1) / 2 * cnt[k] // C(n,2)*c[k]
			} else if k > i && k > j {
				res += cnt[i] * cnt[j] * cnt[k] // 三个不同
			}
		}
	}
	return int(res % MOD_923)
}
