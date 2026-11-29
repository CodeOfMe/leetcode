// 815. Bus Routes
package sol

// BFS 按“乘车次数”分层：travel 是当前层可达的站点集合，
// 每扩展一层 travelTaken 加一；path 是站点 -> 线路索引 的邻接表。
func numBusesToDestination(routes [][]int, source int, target int) int {
    if source == target {
        return 0
    }
    path := map[int][]int{}
    for i, route := range routes {
        for _, bus := range route {
            path[bus] = append(path[bus], i)
        }
    }

    used := map[int]bool{}
    travel := []int{source}
    travelTaken := 0
    for len(travel) > 0 {
        var newTravel []int
        for _, bus := range travel {
            if bus == target {
                return travelTaken
            }
            for _, route := range path[bus] {
                if used[route] {
                    continue
                }
                used[route] = true
                for _, nextBus := range routes[route] {
                    if nextBus != bus {
                        newTravel = append(newTravel, nextBus)
                    }
                }
            }
        }
        travelTaken++
        travel = newTravel
    }
    return -1
}
