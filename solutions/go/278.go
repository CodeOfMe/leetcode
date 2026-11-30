// 278. First Bad Version
package sol

// isBadVersion 是平台预先定义的 API，这里以函数变量声明，供二分调用。
var isBadVersion func(version int) bool

// firstBadVersion 二分查找第一个坏版本，返回 r+1。
func firstBadVersion(n int) int {
	l, r := 0, n // 用 int64 之外的范围在 Go 里 int 已足够（64 位平台），无溢出风险
	for l <= r {
		mid := (l + r) / 2
		if isBadVersion(mid) {
			r = mid - 1 // 在左半部分继续找
		} else {
			l = mid + 1 // 当前不是坏版本
		}
	}
	return r + 1 // r 是最后一个好版本，r+1 即第一个坏版本
}
