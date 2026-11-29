// 1237. Find Positive Integer Solution for a Given Equation
package sol

// LeetCode 会提供 CustomFunction；这里给出最小自洽定义以便单文件编译
type CustomFunction struct{}

func (c *CustomFunction) f(x int, y int) int { return 0 }

func printMoves(customFunction *CustomFunction, z int) [][]int {
    out := [][]int{}
    // 忠实还原 Python 的暴力枚举：对所有 (i, j) 1..z 检查 f(i, j) == z
    for i := 1; i <= z; i++ {
        for j := 1; j <= z; j++ {
            if customFunction.f(i, j) == z {
                out = append(out, []int{i, j})
            }
        }
    }
    return out
}
