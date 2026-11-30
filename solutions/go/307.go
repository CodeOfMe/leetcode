// 307. Range Sum Query - Mutable
package sol

// NumArray307 线段树：数组下标表示，dfs 递归 build/update/query。
type NumArray307 struct {
	tree []int64
	n    int
}

func pow2ceil307(x int) int {
	p := 1
	for p < x {
		p <<= 1
	}
	return p
}

// Constructor307 用线段树构造。
func Constructor307(nums []int) *NumArray307 {
	n := len(nums)
	o := &NumArray307{n: n}
	if n > 0 {
		o.tree = make([]int64, 2*pow2ceil307(n)-1)
		build307(o.tree, nums, 0, 0, n-1)
	}
	return o
}

func build307(tree []int64, nums []int, node, s, e int) {
	if s == e {
		tree[node] = int64(nums[s])
		return
	}
	m := (s + e) / 2
	build307(tree, nums, 2*node+1, s, m)
	build307(tree, nums, 2*node+2, m+1, e)
	tree[node] = tree[2*node+1] + tree[2*node+2]
}

func upd307(tree []int64, node, s, e, idx, val int) {
	if s == e {
		tree[node] = int64(val)
		return
	}
	m := (s + e) / 2
	if s <= idx && idx <= m {
		upd307(tree, 2*node+1, s, m, idx, val)
	} else {
		upd307(tree, 2*node+2, m+1, e, idx, val)
	}
	tree[node] = tree[2*node+1] + tree[2*node+2]
}

func (o *NumArray307) Update(i int, val int) {
	upd307(o.tree, 0, 0, o.n-1, i, val)
}

func qry307(tree []int64, node, s, e, l, r int) int64 {
	if r < s || l > e {
		return 0
	}
	if l <= s && e <= r {
		return tree[node]
	}
	m := (s + e) / 2
	return qry307(tree, 2*node+1, s, m, l, r) + qry307(tree, 2*node+2, m+1, e, l, r)
}

func (o *NumArray307) SumRange(i int, j int) int {
	return int(qry307(o.tree, 0, 0, o.n-1, i, j))
}
