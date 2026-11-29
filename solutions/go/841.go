// 841. Keys and Rooms
package sol

func canVisitAllRooms(rooms [][]int) bool {
    // pool = 未访问房间集合，等价于未访问计数
    n := len(rooms)
    visited := make([]bool, n)
    stack := []int{0}
    remain := n
    for len(stack) > 0 {
        cur := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if !visited[cur] { // pool.discard(当前)
            visited[cur] = true
            remain--
        }
        for _, nex := range rooms[cur] {
            if !visited[nex] { // nex 仍在 pool 才入栈
                stack = append(stack, nex)
            }
        }
    }
    return remain == 0
}
