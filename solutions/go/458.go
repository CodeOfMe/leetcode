// 458. Poor Pigs
package sol

// 每只猪有 (minutesToTest / minutesToDie + 1) 种状态，
// pigs 只猪能编码 states^pigs 个桶，找到最小的 pigs 使其 >= buckets。
func poorPigs(buckets int, minutesToDie int, minutesToTest int) int {
	states := minutesToTest/minutesToDie + 1
	pigs := 0
	cover := 1 // states^pigs
	for cover < buckets {
		cover *= states
		pigs++
	}
	return pigs
}
