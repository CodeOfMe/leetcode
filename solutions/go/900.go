// 900. RLE Iterator
package sol

// RLEIterator：it 为压缩序列的逆序（末尾是第一段的 count），last 记录最近解压值
type RLEIterator struct {
	it   []int
	last int
}

func RLEIteratorConstructor(A []int) RLEIterator {
	rev := make([]int, len(A))
	for i := range A {
		rev[i] = A[len(A)-1-i] // A[::-1]
	}
	return RLEIterator{it: rev, last: -1}
}

func (this *RLEIterator) Next(n int) int {
	for len(this.it) > 0 && this.it[len(this.it)-1] <= n {
		if this.it[len(this.it)-1] != 0 { // 数量>0 时更新 last
			this.last = this.it[len(this.it)-2]
		}
		n -= this.it[len(this.it)-1]
		this.it = this.it[:len(this.it)-2] // pop count 与 value
	}
	if n != 0 && len(this.it) > 0 {
		this.it[len(this.it)-1] -= n // 更新剩余解压次数
		this.last = this.it[len(this.it)-2]
	}
	if len(this.it) == 0 {
		return -1
	}
	return this.last
}
