// 721. Accounts Merge
package sol

import "sort"

// 邻接表 + DFS：把同一账户里的邮箱连成边，连通分量即同一人。
func accountsMerge(accounts [][]string) [][]string {
	edges := map[string][]string{}
	owner := map[string]string{}
	visited := map[string]bool{}
	res := [][]string{}

	for _, acc := range accounts {
		// 首个元素是名字，其余是邮箱；相邻不同邮箱之间连边
		owner[acc[1]] = acc[0]
		for i := 1; i+1 < len(acc); i++ {
			if acc[i] != acc[i+1] {
				edges[acc[i]] = append(edges[acc[i]], acc[i+1])
				edges[acc[i+1]] = append(edges[acc[i+1]], acc[i])
			}
		}
	}

	var explore func(mail string, q *[]string)
	explore = func(mail string, q *[]string) {
		*q = append(*q, mail)
		visited[mail] = true
		for _, v := range edges[mail] {
			if !visited[v] {
				explore(v, q)
			}
		}
	}

	for _, acc := range accounts {
		if !visited[acc[1]] {
			q := []string{}
			explore(acc[1], &q)
			sort.Strings(q)
			row := []string{acc[0]}
			row = append(row, q...)
			res = append(res, row)
		}
	}
	return res
}
