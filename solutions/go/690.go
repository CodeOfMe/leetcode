// 690. Employee Importance
package sol

// Employee 题面私有类型，按 LeetCode Go 模板在文件内定义
type Employee struct {
	Id           int
	Importance   int
	Subordinates []int
}

func getImportance(employees []*Employee, id int) int {
	dic := map[int]*Employee{}
	for _, e := range employees {
		dic[e.Id] = e
	}
	val := 0
	var dfs func(int)
	dfs = func(id int) {
		val += dic[id].Importance
		for _, sub := range dic[id].Subordinates {
			dfs(sub)
		}
	}
	dfs(id)
	return val
}
