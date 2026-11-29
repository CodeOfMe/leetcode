// 212. Word Search II
package sol

// 数组式字典树：节点 0 为根，ch[26] 为子节点编号，term 记录以该节点结尾的单词下标。
type trieNode212 struct {
	ch   [26]int
	term int
}

func findWords(board [][]byte, words []string) []string {
	m := len(board)
	n := 0
	if m > 0 {
		n = len(board[0])
	}
	newNode := func() *trieNode212 { return &trieNode212{ch: [26]int{}, term: -1} }

	// 初始化子节点为 -1
	mkNode := func() *trieNode212 {
		nd := newNode()
		for i := range nd.ch {
			nd.ch[i] = -1
		}
		return nd
	}
	trie := []*trieNode212{mkNode()}
	addWord := func(wi int) {
		cur := 0
		for _, c := range words[wi] {
			idx := int(c - 'a')
			if trie[cur].ch[idx] == -1 {
				trie[cur].ch[idx] = len(trie)
				trie = append(trie, mkNode())
			}
			cur = trie[cur].ch[idx]
		}
		trie[cur].term = wi
	}
	for wi := range words {
		addWord(wi)
	}

	visited := make([][]bool, m)
	for i := range visited {
		visited[i] = make([]bool, n)
	}
	res := []string{}
	resSet := map[string]bool{}

	var explore func(i, j, cur int)
	explore = func(i, j, cur int) {
		visited[i][j] = true
		t := trie[cur].term
		if t >= 0 && !resSet[words[t]] {
			res = append(res, words[t])
			resSet[words[t]] = true
		}
		dx := [4]int{-1, 1, 0, 0}
		dy := [4]int{0, 0, -1, 1}
		for d := 0; d < 4; d++ {
			x, y := i+dx[d], j+dy[d]
			if x >= 0 && x < m && y >= 0 && y < n && !visited[x][y] {
				c := int(board[x][y] - 'a')
				if c >= 0 && c < 26 && trie[cur].ch[c] != -1 {
					explore(x, y, trie[cur].ch[c])
				}
			}
		}
		visited[i][j] = false
	}

	for i := 0; i < m; i++ {
		for j := 0; j < n; j++ {
			c := int(board[i][j] - 'a')
			if c >= 0 && c < 26 && trie[0].ch[c] != -1 {
				explore(i, j, trie[0].ch[c])
			}
		}
	}
	return res
}
