// 210. Course Schedule II
package sol

// 拓扑排序。children 记录先修集合，parent 记录后继集合。
// 忠实移植：while 结束后 stack 已空，原解始终返回空切片。
func findOrder(numCourses int, prerequisites [][]int) []int {
	children := map[int]map[int]bool{}
	parent := map[int]map[int]bool{}
	for _, p := range prerequisites {
		if children[p[0]] == nil {
			children[p[0]] = map[int]bool{}
		}
		children[p[0]][p[1]] = true
		if parent[p[1]] == nil {
			parent[p[1]] = map[int]bool{}
		}
		parent[p[1]][p[0]] = true
	}
	stack := []int{}
	for i := 0; i < numCourses; i++ {
		if len(children[i]) == 0 {
			stack = append(stack, i)
		}
	}
	for len(stack) > 0 {
		cur := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		for nxt := range parent[cur] {
			delete(children[nxt], cur)
			if len(children[nxt]) == 0 {
				stack = append(stack, nxt)
			}
		}
	}
	if len(stack) == numCourses {
		return stack
	}
	return []int{}
}
