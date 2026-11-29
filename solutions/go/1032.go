// 1032. Stream of Characters
package sol

// trieNode 前向 Trie 节点，end 标记单词结尾（对应 Python 里的 '#'）
type trieNode struct {
	next [26]*trieNode
	end  bool
}

// StreamChecker 用 waiting 保存当前正在匹配的节点集合（模拟 NFA）
type StreamChecker struct {
	root    *trieNode
	waiting []*trieNode
}

func Constructor(words []string) StreamChecker {
	root := &trieNode{}
	for _, w := range words { // 构建 Trie 树并插入所有单词
		cur := root
		for _, ch := range w {
			idx := int(ch - 'a')
			if cur.next[idx] == nil {
				cur.next[idx] = &trieNode{}
			}
			cur = cur.next[idx]
		}
		cur.end = true
	}
	return StreamChecker{root: root}
}

func (this *StreamChecker) Query(letter byte) bool {
	idx := int(letter - 'a')
	// waiting = [node[letter] for node in waiting + [trie] if letter in node]
	nw := make([]*trieNode, 0, len(this.waiting)+1)
	for _, nd := range this.waiting {
		if nd.next[idx] != nil {
			nw = append(nw, nd.next[idx])
		}
	}
	if this.root.next[idx] != nil {
		nw = append(nw, this.root.next[idx])
	}
	this.waiting = nw
	for _, nd := range nw { // any("#" in node)
		if nd.end {
			return true
		}
	}
	return false
}
