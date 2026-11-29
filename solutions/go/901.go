// 901. Online Stock Span
package sol

// StockSpanner：arr 价格序列，res 对应跨度
type StockSpanner struct {
	arr []int
	res []int
}

func StockSpannerConstructor() StockSpanner {
	return StockSpanner{}
}

func (this *StockSpanner) Next(price int) int {
	var span int
	if len(this.arr) > 0 && this.arr[len(this.arr)-1] > price {
		span = 1 // 前一日更贵，跨度为 1
	} else {
		i := len(this.arr) - 1
		for i >= 0 {
			if this.arr[i] <= price && this.res[i] != 0 {
				i -= this.res[i] // 跳过可合并前段
			} else {
				break
			}
		}
		span = len(this.arr) - i
	}
	this.arr = append(this.arr, price)
	this.res = append(this.res, span)
	return span
}
