// 208. Implement Trie (Prefix Tree)
package sol

type trieNode struct {
	children [26]*trieNode
	last     bool
}

type Trie struct {
	root *trieNode
}

// move: 沿 word 下行；mode 1 插入、2 查找单词、3 查找前缀。
func (t *Trie) move(word string, mode int) bool {
	cur := t.root
	for _, c := range word {
		idx := c - 'a'
		if cur.children[idx] == nil {
			if mode != 1 {
				return false
			}
			cur.children[idx] = &trieNode{}
		}
		cur = cur.children[idx]
	}
	if mode == 1 {
		cur.last = true
		return true
	}
	return mode == 3 || cur.last
}

func Constructor() Trie {
	return Trie{root: &trieNode{}}
}

func (this *Trie) Insert(word string) {
	this.move(word, 1)
}

func (this *Trie) Search(word string) bool {
	return this.move(word, 2)
}

func (this *Trie) StartsWith(prefix string) bool {
	return this.move(prefix, 3)
}
