// 118. Pascal's Triangle
package sol

// generate 生成杨辉三角的前 numRows 行
func generate(numRows int) [][]int {
    res := [][]int{}
    if numRows <= 0 {
        return res // 非正返回空
    }
    res = append(res, []int{1}) // 首行 [1]
    for r := 1; r < numRows; r++ {
        row := make([]int, r+1)
        row[0] = 1 // 首元素固定 1
        row[r] = 1 // 末元素固定 1
        // 中间元素为上一行相邻两元素之和
        for i := 1; i < r; i++ {
            row[i] = res[r-1][i-1] + res[r-1][i]
        }
        res = append(res, row)
    }
    return res
}
