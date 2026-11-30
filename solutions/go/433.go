// 433. Minimum Genetic Mutation
package sol

// minMutation 广度优先逐层扩展：每层尝试替换单个字符，命中基因库后移除避免重复访问
func minMutation(start string, end string, bank []string) int {
	genes := map[string]bool{}
	for _, s := range bank {
		genes[s] = true
	}
	bfs := []string{start}
	cnt := 0
	for len(bfs) > 0 {
		arr := []string{}
		for _, g := range bfs {
			if g == end {
				return cnt
			}
			for i := 0; i < len(g); i++ {
				for _, c := range []byte{'A', 'G', 'T', 'C'} {
					if c == g[i] {
						continue
					}
					s := g[:i] + string(c) + g[i+1:]
					if genes[s] {
						arr = append(arr, s)
						delete(genes, s)
					}
				}
			}
		}
		bfs = arr
		cnt++
	}
	return -1
}
