// 211. Design Add and Search Words Data Structure
package sol

type trieNode211 struct {
	children [26]*trieNode211
	last     bool
}

type WordDictionary struct {
	root *trieNode211
}

func Constructor211() WordDictionary {
	return WordDictionary{root: &trieNode211{}}
}

func (this *WordDictionary) AddWord(word string) {
	cur := this.root
	for _, c := range word {
		idx := c - 'a'
		if cur.children[idx] == nil {
			cur.children[idx] = &trieNode211{}
		}
		cur = cur.children[idx]
	}
	cur.last = true
}

func (this *WordDictionary) Search(word string) bool {
	// words 保存当前层候选节点集合，逐字符扩展。
	words := []*trieNode211{this.root}
	for _, c := range word {
		var next []*trieNode211
		if c == '.' {
			for _, node := range words {
				for i := 0; i < 26; i++ {
					if node.children[i] != nil {
						next = append(next, node.children[i])
					}
				}
			}
		} else {
			idx := c - 'a'
			for _, node := range words {
				if node.children[idx] != nil {
					next = append(next, node.children[idx])
				}
			}
		}
		words = next
	}
	for _, node := range words {
		if node.last {
			return true
		}
	}
	return false
}
