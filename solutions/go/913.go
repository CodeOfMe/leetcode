// 913. Cat and Mouse
package sol

func contains(lst []int, v int) bool {
    for _, x := range lst {
        if x == v { return true }
    }
    return false
}

// catMouseGame 忠实移植 Python 的递归 + 记忆化搜索，
// 三态记忆：-1 未知，0 假，1 真。
func catMouseGame(graph [][]int) int {
    n := len(graph)
    mouseWin := make([][]int, n)
    catWin := make([][]int, n)
    for i := 0; i < n; i++ {
        mouseWin[i] = make([]int, n)
        catWin[i] = make([]int, n)
        for j := 0; j < n; j++ {
            mouseWin[i][j] = -1
            catWin[i][j] = -1
        }
    }
    mouseVisited := make([]bool, n)
    catVisited := make([]bool, n)

    var isMouseWin func(mouse, cat int) bool
    isMouseWin = func(mouse, cat int) bool {
        if mouse == 0 { return true }
        if mouseWin[mouse][cat] != -1 { return mouseWin[mouse][cat] == 1 }
        mouseVisited[mouse] = true
        for _, mouseMove := range graph[mouse] {
            if mouseMove == 0 || (!contains(graph[cat], mouseMove) && mouseMove != cat) {
                if !mouseVisited[mouseMove] {
                    flag := true
                    for _, catMove := range graph[cat] {
                        if catMove != 0 && !isMouseWin(mouseMove, catMove) { flag = false; break }
                    }
                    if flag {
                        mouseVisited[mouse] = false
                        mouseWin[mouse][cat] = 1
                        return true
                    }
                }
            }
        }
        mouseVisited[mouse] = false
        mouseWin[mouse][cat] = 0
        return false
    }

    var isCatWin func(mouse, cat int) bool
    isCatWin = func(mouse, cat int) bool {
        if mouse == 0 { return false }
        if catWin[mouse][cat] != -1 { return catWin[mouse][cat] == 1 }
        catVisited[cat] = true
        for _, mouseMove := range graph[mouse] {
            if mouseMove == 0 || (!contains(graph[cat], mouseMove) && mouseMove != cat) {
                flag := true
                for _, catMove := range graph[cat] {
                    if catMove != 0 && !catVisited[catMove] && !isCatWin(mouseMove, catMove) { flag = false; break }
                }
                if !flag {
                    catVisited[cat] = false
                    catWin[mouse][cat] = 0
                    return false
                }
            }
        }
        catVisited[cat] = false
        catWin[mouse][cat] = 1
        return true
    }

    if isMouseWin(1, 2) { return 1 }
    if isCatWin(1, 2) { return 2 }
    return 0
}
