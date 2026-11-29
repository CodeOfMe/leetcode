// 1184. Distance Between Bus Stops
package sol

func distanceBetweenBusStops(distance []int, start int, destination int) int {
    a, b := start, destination
    if a > b {
        a, b = b, a
    }
    clockwise, total := 0, 0
    for i := 0; i < len(distance); i++ {
        total += distance[i]
        if i >= a && i < b {
            clockwise += distance[i]
        }
    }
    counter := total - clockwise
    if clockwise < counter {
        return clockwise
    }
    return counter
}
