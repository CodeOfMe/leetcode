// 207. Course Schedule
package sol

// 三色 DFS 检测环：-1 未访问，0 正在访问，1 已完全访问。
func canFinish(numCourses int, prerequisites [][]int) bool {
	route := make([][]int, numCourses)
	for _, p := range prerequisites {
		route[p[1]] = append(route[p[1]], p[0])
	}
	visited := make([]int, numCourses)
	for i := range visited {
		visited[i] = -1
	}
	var cycle func(course int) bool
	cycle = func(course int) bool {
		visited[course] = 0
		for _, nxt := range route[course] {
			if visited[nxt] == 0 || (visited[nxt] == -1 && cycle(nxt)) {
				return true
			}
		}
		visited[course] = 1
		return false
	}
	for i := 0; i < numCourses; i++ {
		if visited[i] == -1 && cycle(i) {
			return false
		}
	}
	return true
}
