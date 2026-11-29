// 895. Maximum Frequency Stack
package sol

// FreqStack：freq 记录每个元素频率，stacks 按频率分组，maxFreq 为当前最大频率
type FreqStack struct {
	freq    map[int]int
	stacks  map[int][]int
	maxFreq int
}

func FreqStackConstructor() FreqStack {
	return FreqStack{freq: map[int]int{}, stacks: map[int][]int{}, maxFreq: 0}
}

func (this *FreqStack) Push(x int) {
	this.freq[x]++ // freq[x] += 1
	if this.freq[x] > this.maxFreq {
		this.maxFreq = this.freq[x] // 更新最大频率
	}
	this.stacks[this.freq[x]] = append(this.stacks[this.freq[x]], x)
}

func (this *FreqStack) Pop() int {
	f := this.maxFreq
	stk := this.stacks[f]
	num := stk[len(stk)-1] // 弹出最大频率栈顶
	this.stacks[f] = stk[:len(stk)-1]
	this.freq[num]--
	if len(this.stacks[f]) == 0 {
		this.maxFreq-- // 该频率栈空则降频
	}
	return num
}
